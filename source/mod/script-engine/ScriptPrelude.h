#pragma once
// Lua side of the script engine: events, timers, coroutines, per-level scope,
// persistent store, sandboxed require/load. Runs once per Lua state with
// (raw_log, raw_read, raw_save, stored_text, traceback, build, raw_host).
namespace ScriptCore {
static const char prelude[]=R"LUA(
local raw_log, raw_read, raw_save, stored, traceback, build, raw_host, builtin_draw, builtin_tracer, builtin_debugmode, store_limit = ...
local builtin = { draw = builtin_draw, tracer = builtin_tracer, debugmode = builtin_debugmode }
local pack, unpack, floor = table.pack, table.unpack, math.floor
local handlers, timers, threads = {}, {}, {}
local order, ticks, scope, level, level_env = 0, 0, "global", nil, nil

local function report(where, err) raw_log("ERROR in " .. where .. ": " .. tostring(err)) end
local function safe(where, fn, ...)
  local r = pack(xpcall(fn, traceback, ...))
  if not r[1] then report(where, r[2]) return nil end
  return unpack(r, 2, r.n)
end
local function scoped(owner, where, fn, ...)
  local saved = scope
  scope = owner
  local r = pack(safe(where, fn, ...))
  scope = saved
  return unpack(r, 1, r.n)
end

function log(...)
  local t = pack(...)
  for i = 1, t.n do t[i] = tostring(t[i]) end
  raw_log(table.concat(t, " "))
end
print = log

-- sandbox: text chunks only, no file access outside the script folders
local rawload = load
function load(chunk, name, mode, ...)
  if select("#", ...) > 0 then return rawload(chunk, name, "t", (...)) end
  return rawload(chunk, name, "t")
end
dofile, loadfile = nil, nil
string.dump = nil

game = { build = build, level = nil }
-- Ticks since the current level started (timers keep their own running count).
local level_base = 0
function game.ticks() return ticks - level_base end

-- events ---------------------------------------------------------------
function on(event, fn, filter)
  if type(event) ~= "string" or type(fn) ~= "function" then
    error("on(event, function [, filter]) expected", 2)
  end
  order = order + 1
  local list = handlers[event]
  if not list then list = {} handlers[event] = list end
  list[#list + 1] = { id = order, fn = fn, filter = filter, scope = scope }
  return order
end
function off(id)
  for _, list in pairs(handlers) do
    for i = #list, 1, -1 do
      if list[i].id == id then list[i].dead = true table.remove(list, i) return true end
    end
  end
  if timers[id] then timers[id] = nil return true end
  return false
end
cancel = off

local resume
local function dispatch(event, ...)
  local result
  local first = ...
  local list = handlers[event]
  if list then
    local snapshot = { unpack(list) }
    for i = 1, #snapshot do
      local h = snapshot[i]
      if not h.dead and (h.filter == nil or h.filter == first) then
        local r = scoped(h.scope, "on('" .. event .. "')", h.fn, ...)
        if result == nil then result = r end
      end
    end
  end
  local waiting
  for co, st in pairs(threads) do
    if st.event == event and (st.filter == nil or st.filter == first) then
      waiting = waiting or {}
      waiting[#waiting + 1] = { co = co, id = st.id, epoch = st.epoch }
    end
  end
  if waiting then
    table.sort(waiting, function(a, b) return a.id < b.id end)
    for i = 1, #waiting do
      local entry = waiting[i]
      local st = threads[entry.co]
      if st and st.epoch == entry.epoch then resume(entry.co, ...) end
    end
  end
  return result
end
function emit(event, ...)
  if type(event) ~= "string" then error("emit(event, ...) expected", 2) end
  return dispatch(event, ...)
end

-- coroutines -----------------------------------------------------------
resume = function(co, ...)
  local st = threads[co]
  st.epoch = st.epoch + 1  -- a nested dispatch may consume the snapshot's original wait
  st.wake, st.event, st.filter = nil, nil, nil
  local saved = scope
  scope = st.scope
  local r = pack(coroutine.resume(co, ...))
  scope = saved
  if not r[1] then report("run()", traceback(co, tostring(r[2]))) threads[co] = nil return end
  if coroutine.status(co) == "dead" then threads[co] = nil return end
  if r[2] == "wait" then st.wake = ticks + r[3]
  elseif r[2] == "event" then st.event, st.filter = r[3], r[4]
  else report("run()", "coroutine.yield used outside wait()/wait_event()") threads[co] = nil end
end
function run(fn, ...)
  if type(fn) ~= "function" then error("run(function, ...) expected", 2) end
  local co = coroutine.create(fn)
  order = order + 1
  threads[co] = { co = co, id = order, scope = scope, epoch = 0 }
  resume(co, ...)
  return co
end
function wait(n)
  if not coroutine.isyieldable() then error("wait() works only inside run(function() ... end)", 2) end
  n = floor(tonumber(n) or 1)
  if n < 1 then n = 1 end
  coroutine.yield("wait", n)
end
function wait_event(event, filter)
  if not coroutine.isyieldable() then error("wait_event() works only inside run(function() ... end)", 2) end
  if type(event) ~= "string" then error("wait_event(event [, filter]) expected", 2) end
  return coroutine.yield("event", event, filter)
end

-- timers ---------------------------------------------------------------
local function timer(n, fn, repeating)
  if type(fn) ~= "function" then error((repeating and "every" or "after") .. "(ticks, function) expected", 3) end
  n = floor(tonumber(n) or 1)
  if n < 1 then n = 1 end
  order = order + 1
  timers[order] = { at = ticks + n, fn = fn, every = repeating and n or nil, scope = scope }
  return order
end
function after(n, fn) return timer(n, fn, false) end
function every(n, fn) return timer(n, fn, true) end

-- persistent store -----------------------------------------------------
local data, dirty = {}, false
if stored then
  local f = rawload("return " .. stored, "=store", "t", {})
  local ok, t = false, nil
  if f then ok, t = pcall(f) end
  if ok and type(t) == "table" then data = t else report("store", "saved data is damaged; starting empty") end
end
-- Bound the serialized profile, including escaped strings, keys and punctuation.
-- This is the same byte limit as the native reader; an accepted value must be reloadable.
store_limit = store_limit or 4 * 1024 * 1024
local function ser(value)
  local left = store_limit
  local function spend(bytes)
    if bytes > left then error("store: saved data exceeds the byte limit", 0) end
    left = left - bytes
  end
  local function encode(v, depth)
    local t, encoded = type(v)
    if t == "number" then
      if v ~= v or v == math.huge or v == -math.huge then error("store: number is not finite", 0) end
      encoded = string.format(math.type(v) == "integer" and "%d" or "%.17g", v)
    elseif t == "boolean" then encoded = tostring(v)
    elseif t == "string" then
      if #v > left then error("store: saved data exceeds the byte limit", 0) end
      encoded = string.format("%q", v)
    elseif t == "table" and depth < 8 then
      spend(2)
      local keys = {}
      for k in next, v do
        if type(k) ~= "string" and type(k) ~= "number" then
          error("store: table key must be text or number", 0)
        end
        spend(#keys == 0 and 3 or 4)  -- '[' ... ']=' and the optional comma
        keys[#keys + 1] = k
      end
      table.sort(keys, function(a, b)
        if type(a) == type(b) then return a < b end
        return type(a) == "number"
      end)
      local out = {}
      for i, k in ipairs(keys) do out[i] = "[" .. encode(k, depth + 1) .. "]=" .. encode(rawget(v, k), depth + 1) end
      return "{" .. table.concat(out, ",") .. "}"
    else error("store: unsupported value (" .. t .. ")", 0) end
    spend(#encoded)
    return encoded
  end
  return encode(value, 0)
end
local store_error
local function save_failed(problem)
  if store_error ~= problem then report("store", problem) end
  store_error = problem
  return false
end
local function flush()
  if not dirty then return true end
  local ok, text = pcall(ser, data)
  if not ok then return save_failed(text) end
  if raw_save(text) ~= true then return save_failed("write failed; changes remain pending") end
  dirty, store_error = false, nil
  return true
end
store = {}
function store.get(key, default)
  local v = data[key]
  if v == nil then return default end
  return v
end
function store.set(key, value)
  if type(key) ~= "string" then error("store.set(key, value): key must be text", 2) end
  local old = data[key]
  data[key] = value
  local ok, err = pcall(ser, data)
  if not ok then data[key] = old error(err, 2) end
  dirty = true
end
function store.save() return flush() end
-- state: a plain table for the running level. Emptied (in place) when a level ends, so a restarted
-- level starts clean; never written to disk (use store for what must outlive the game).
state = {}

-- helpers: math, text, tables ------------------------------------------------
function math.clamp(v, lo, hi) if v < lo then return lo elseif v > hi then return hi end return v end
function math.lerp(a, b, t) return a + (b - a) * t end
function math.round(v, step) step = step or 1 return math.floor(v / step + 0.5) * step end
function math.sign(v) return v > 0 and 1 or v < 0 and -1 or 0 end
function math.dist(x1, y1, x2, y2) local dx, dy = x2 - x1, y2 - y1 return math.sqrt(dx * dx + dy * dy) end
function math.chance(p) return math.random() < p end                 -- true with probability p (0..1)
function math.pick(list) if type(list) ~= "table" or #list == 0 then return nil end return list[math.random(#list)] end
function string.split(s, sep, plain)
  sep = sep or ","
  local out, from = {}, 1
  if sep == "" then for c in s:gmatch(".") do out[#out + 1] = c end return out end
  while true do
    local a, b = s:find(sep, from, plain ~= false)
    if not a then out[#out + 1] = s:sub(from) break end
    out[#out + 1] = s:sub(from, a - 1)
    from = b + 1
  end
  return out
end
function string.trim(s) return (s:gsub("^%s+", ""):gsub("%s+$", "")) end
function string.starts(s, prefix) return s:sub(1, #prefix) == prefix end
function string.ends(s, suffix) return suffix == "" or s:sub(-#suffix) == suffix end
function table.copy(t, seen)
  if type(t) ~= "table" then return t end
  seen = seen or {}
  if seen[t] then return seen[t] end
  local c = {}
  seen[t] = c
  for k, v in pairs(t) do c[table.copy(k, seen)] = table.copy(v, seen) end
  return c
end
function table.keys(t) local out = {} for k in pairs(t) do out[#out + 1] = k end return out end
function table.count(t) local n = 0 for _ in pairs(t) do n = n + 1 end return n end
function table.contains(t, value) for _, v in pairs(t) do if v == value then return true end end return false end
function table.find(t, value) for k, v in pairs(t) do if v == value then return k end end return nil end
-- A value as readable text: tables are shown with their contents (two levels, 30 items).
function table.dump(v, depth, seen)
  depth = depth or 2
  if type(v) == "string" then return string.format("%q", v) end
  if type(v) ~= "table" then return tostring(v) end
  seen = seen or {}
  if seen[v] then return "{...}" end
  if depth <= 0 then return "{" .. table.count(v) .. " items}" end
  seen[v] = true
  local keys = table.keys(v)
  table.sort(keys, function(a, b)
    if type(a) == type(b) and (type(a) == "number" or type(a) == "string") then return a < b end
    return type(a) < type(b)
  end)
  local parts, n = {}, 0
  for i, k in ipairs(keys) do
    if i > 30 then parts[#parts + 1] = "... (" .. #keys .. ")" break end
    local key = (math.type(k) == "integer" and k == i) and "" or
      ((type(k) == "string" and k:match("^[%a_][%w_]*$")) and k .. " = " or "[" .. table.dump(k, 0, seen) .. "] = ")
    parts[#parts + 1] = key .. table.dump(v[k], depth - 1, seen)
  end
  seen[v] = nil
  return "{ " .. table.concat(parts, ", ") .. " }"
end
function dump(...)
  local out = {}
  for i = 1, select("#", ...) do out[#out + 1] = table.dump((select(i, ...))) end
  raw_log(table.concat(out, "  "))
end

-- modules --------------------------------------------------------------
local loaded = {}
local function run_file(path, env)
  local src = raw_read(path)
  if not src then return false end
  local chunk, err = rawload(src, "@" .. path, "t", env or _G)
  if not chunk then report(path, err) return false end
  safe(path, chunk)
  return true
end
function require(name)
  if type(name) ~= "string" or not name:match("^[%w_%-/]+$") or name:find("//", 1, true)
     or name:sub(1, 1) == "/" or name:sub(-1) == "/" then
    error("require: bad module name", 2)
  end
  if loaded[name] ~= nil then return loaded[name] end
  local path = "scripts/" .. name .. ".lua"
  local src = raw_read(path) or builtin[name]      -- a file in modloader.bnd overrides a built-in module
  if not src then error("require: module not found: " .. path, 2) end
  local chunk, err = rawload(src, "@" .. path, "t", _G)
  if not chunk then error(err, 2) end
  local r = chunk(name)
  if r == nil then r = true end
  loaded[name] = r
  return r
end
-- Run scripts/<name>.lua now (every call runs it again, unlike require), in the
-- current environment (the level's inside a level). Extra arguments arrive as `...`.
--   script.run("tricks/fart", "lir/sofa")      -- scripts/tricks/fart.lua
script = {}
function script.run(name, ...)
  if type(name) ~= "string" or not name:match("^[%w_%-/]+$") or name:find("//", 1, true)
     or name:sub(1, 1) == "/" or name:sub(-1) == "/" then
    error("script.run: a script name like \"tricks/fart\" expected (scripts/<name>.lua)", 2)
  end
  local path = "scripts/" .. name .. ".lua"
  local src = raw_read(path)
  if not src then error("script.run: not found: " .. path, 2) end
  local chunk, err = rawload(src, "@" .. path, "t", level_env or _G)
  if not chunk then error(err, 2) end
  return chunk(...)
end
-- Is there such a script file?
function script.exists(name) return type(name) == "string" and name:match("^[%w_%-/]+$") ~= nil and raw_read("scripts/" .. name .. ".lua") ~= nil end
-- Forget a module so the next require loads it again.
function script.unload(name) loaded[name] = nil return true
end

-- menu pages -----------------------------------------------------------
local kinds = { click = true, double = true, rclick = true, enter = true, leave = true,
                down = true, up = true, hold = true, hover = true, change = true, ["end"] = true }
menu = {}
local function text_arg(value, what, depth)
  if type(value) ~= "string" or value == "" then error(what .. " must be text", depth or 3) end
end
-- mod.read(path): the text of a file inside modloader.bnd (nil when it is not there), e.g. mod.read("docs/help.md").
mod = {}
function mod.read(path)
  text_arg(path, "mod.read: path")
  return raw_read(path)
end
-- a page file or an extra of a page: modloader.bnd first, then the game's gamedata.bnd (where the stock dialogs live)
local function read_page_file(path)
  local text = raw_read(path)
  if text then return text end
  local s = raw_host("gamedata_read", path)
  return type(s) == "string" and s or nil
end
-- Pages can carry content that is not a picture. Besides <animation>/<button>/<text> a dialog xml may hold
--   <markdown file="docs/help.md" x="24" y="24" w="380" size="14" face="Arial" gap="8" />
--   <vector   file="gui/logo.svg"  x="24" y="24" w="200" />
-- menu.open lays them out as soon as the page is really open (the game itself ignores these tags).
local function tag_attrs(tag)
  local a = {}
  for k, v in tag:gmatch('([%w_%-]+)%s*=%s*"([^"]*)"') do a[k] = v end
  return a
end
local function page_extras(page, xml)
  local n = 0
  for tag in xml:gmatch("<markdown%s[^>]*>") do
    n = n + 1
    local a = tag_attrs(tag)
    local text = a.file and read_page_file(a.file)
    if not text then log("menu.open('" .. page .. "'): <markdown file=\"" .. tostring(a.file) .. "\"> was not found in modloader.bnd or gamedata.bnd; check the path (forward slashes, e.g. docs/help.md)")
    else menu.markdown(page, a.name or ("md" .. n), text, { x = tonumber(a.x), y = tonumber(a.y), w = tonumber(a.w), size = tonumber(a.size),
           face = a.face, gap = tonumber(a.gap), indent = tonumber(a.indent) }) end
  end
  for tag in xml:gmatch("<vector%s[^>]*>") do
    n = n + 1
    local a = tag_attrs(tag)
    local name, tries = a.name or ("vec" .. n), 0
    local function attempt()
      if menu.is_open(page) then
        local ok, err = pcall(function() return require("draw").svg(page, name, a.file or "", { x = tonumber(a.x), y = tonumber(a.y), w = tonumber(a.w), h = tonumber(a.h) }) end)
        if not ok then log("menu.open('" .. page .. "'): <vector> " .. tostring(err)) end
      elseif tries < 60 then tries = tries + 1 ui.after(50, attempt) end
    end
    attempt()
  end
end
function menu.open(page, file)
  text_arg(page, "menu.open: page name") text_arg(file, "menu.open: file")
  local ok = raw_host("menu_open", page, file) == true
  if ok then
    local xml = raw_host("menu_xml", file)
    if type(xml) ~= "string" then xml = read_page_file(file) end -- legacy hosts and test seams
    if xml and (xml:find("<markdown", 1, true) or xml:find("<vector", 1, true)) then page_extras(page, xml) end
  end
  return ok
end
function menu.close(page)
  text_arg(page, "menu.close: page name")
  return raw_host("menu_close", page) == true
end
function menu.is_open(page)
  text_arg(page, "menu.is_open: page name")
  return raw_host("menu_is_open", page) == true
end
-- Internal identity of the current native dialog, not its name or reused address.
function menu._generation(page) return raw_host("menu_generation", page) end
-- Text: <text> elements and button labels. menu.text(page, el) gives the last text set by a script.
-- Fonts are the names of fonts.xml (font.list()); font.define adds new ones from installed faces.
function menu.text(page, element, value)
  text_arg(page, "menu.text: page name") text_arg(element, "menu.text: element name")
  if value == nil then return raw_host("menu_text_get", page, element) end
  return raw_host("menu_text", page, element, tostring(value)) == true
end
function menu.color(page, element, r, g, b)
  text_arg(page, "menu.color: page name") text_arg(element, "menu.color: element name")
  if math.type(r) == nil or math.type(g) == nil or math.type(b) == nil then error("menu.color: r, g, b must be numbers 0..255", 2) end
  return raw_host("menu_text_color", page, element, math.floor(r), math.floor(g), math.floor(b)) == true
end
function menu.font(page, element, name)
  text_arg(page, "menu.font: page name") text_arg(element, "menu.font: element name") text_arg(name, "menu.font: font name")
  return raw_host("menu_font", page, element, name) == true
end
function menu.align(page, element, h, v, multiline)
  text_arg(page, "menu.align: page name") text_arg(element, "menu.align: element name")
  return raw_host("menu_align", page, element, h or "", v or "", multiline) == true
end
-- menu.text_height(page, element): the height in pixels the engine measured for the laid out text (nil if unknown).
function menu.text_height(page, element)
  text_arg(page, "menu.text_height: page name") text_arg(element, "menu.text_height: element name")
  local h = raw_host("menu_text_height", page, element)
  return math.type(h) ~= nil and h or nil
end
-- menu.add_text(page, name, { x=, y=, w=, h=, font=, text=, color={r,g,b}, align=, valign=, multiline= })
function menu.add_text(page, name, opts)
  text_arg(page, "menu.add_text: page name") text_arg(name, "menu.add_text: element name")
  opts = opts or {}
  local font_name = opts.font or "menu_normal"
  if not raw_host("menu_add_text", page, name, math.floor(opts.x or 0), math.floor(opts.y or 0),
      math.floor(opts.w or 200), math.floor(opts.h or 20), font_name) then return false end
  if opts.color then menu.color(page, name, opts.color[1] or 255, opts.color[2] or 255, opts.color[3] or 255) end
  if opts.align or opts.valign or opts.multiline ~= nil then menu.align(page, name, opts.align, opts.valign, opts.multiline) end
  menu.text(page, name, opts.text or "")
  return true
end
-- Markdown for menu pages ---------------------------------------------------
-- menu.markdown(page, name, text [, opts]) lays Markdown out as <text> elements on an open page:
--   # / ## / ### headings, paragraphs (lines joined, wrapped by the engine), - or * or 1. lists, > quotes,
--   ``` code blocks, --- rules, blank line = paragraph break. A line that is wholly **bold** (or __bold__) gets the
--   bold font, a wholly *italic* line the italic one; emphasis marks inside a sentence are stripped (one text
--   element has one font and the engine cannot measure a run, so words cannot be mixed in one line).
-- opts: x, y, w (default 0, 0, 600), gap (pixels between blocks, 8), indent (list indent, 24), face ("Arial"),
--   size (body size, 16), colors = { h1 = {r,g,b}, h2, h3, p, li, quote, code, hr } (each optional).
-- Call it right after menu.open: the text is added as soon as the page is really open (handle.ready turns true then).
-- Returns a handle { names = {...}, bottom = y below the last block, ready = bool, hide = function(shown) }.
-- menu.markdown_parse(text) is the plain parser: a list of { kind, text, bold, italic }.
local function md_inline(t)
  t = t:gsub("`([^`]*)`", "%1")
  t = t:gsub("%*%*(.-)%*%*", "%1"):gsub("__(.-)__", "%1")
  t = t:gsub("%*([^%*]+)%*", "%1"):gsub("%f[%w_]_([^_]+)_%f[^%w_]", "%1")
  t = t:gsub("%[([^%]]*)%]%([^%)]*%)", "%1")
  return t
end
function menu.markdown_parse(src)
  if type(src) ~= "string" then error("menu.markdown_parse: text expected", 2) end
  local blocks, para, code = {}, nil, nil
  local function flush()
    if para then
      local joined = table.concat(para, " ")
      local bold = joined:match("^%*%*.+%*%*$") ~= nil or joined:match("^__.+__$") ~= nil
      local italic = not bold and (joined:match("^%*[^%*].*%*$") ~= nil or joined:match("^_[^_].*_$") ~= nil)
      blocks[#blocks + 1] = { kind = "p", text = md_inline(joined), bold = bold, italic = italic }
      para = nil
    end
  end
  for line in (src:gsub("\r", "") .. "\n"):gmatch("(.-)\n") do
    if code then
      if line:match("^%s*```") then blocks[#blocks + 1] = { kind = "code", text = table.concat(code, "\n") } code = nil
      else code[#code + 1] = line end
    elseif line:match("^%s*```") then flush() code = {}
    elseif line:match("^%s*$") then flush()
    else
      local hashes, rest = line:match("^(#+)%s+(.-)%s*#*%s*$")
      local item = line:match("^%s*[%-%*%+]%s+(.*)$") or line:match("^%s*%d+[%.%)]%s+(.*)$")
      local quote = line:match("^%s*>%s?(.*)$")
      if hashes and #hashes <= 6 then
        flush() blocks[#blocks + 1] = { kind = "h" .. math.min(#hashes, 3), text = md_inline(rest) }
      elseif line:match("^%s*[%-%*_][%-%*_ ][%-%*_ ]*$") and #line:gsub("%s", "") >= 3 then
        flush() blocks[#blocks + 1] = { kind = "hr", text = "" }
      elseif item then
        flush() blocks[#blocks + 1] = { kind = "li", text = md_inline(item), number = line:match("^%s*(%d+)[%.%)]") }
      elseif quote then
        flush() blocks[#blocks + 1] = { kind = "quote", text = md_inline(quote) }
      else
        para = para or {}
        para[#para + 1] = (line:gsub("^%s+", ""):gsub("%s+$", ""))
      end
    end
  end
  if code then blocks[#blocks + 1] = { kind = "code", text = table.concat(code, "\n") } end
  flush()
  return blocks
end
function menu.markdown(page, name, src, opts)
  text_arg(page, "menu.markdown: page name") text_arg(name, "menu.markdown: element name prefix")
  opts = opts or {}
  -- src may be a path to a .md file inside modloader.bnd
  if type(src) == "string" and src:match("%.md$") and not src:find("\n", 1, true) then
    local file = raw_read(src)
    if not file then error("menu.markdown: file '" .. src .. "' is not in modloader.bnd", 2) end
    src = file
  end
  local x, y, w = opts.x or 0, opts.y or 0, opts.w or 600
  local gap, indent, face, size = opts.gap or 8, opts.indent or 24, opts.face or "Arial", opts.size or 16
  local colors = { h1 = { 255, 214, 102 }, h2 = { 255, 214, 102 }, h3 = { 255, 255, 255 }, p = { 230, 230, 230 },
                   li = { 230, 230, 230 }, quote = { 170, 200, 255 }, code = { 150, 255, 150 }, hr = { 120, 120, 120 } }
  if opts.colors then for k, v in pairs(opts.colors) do colors[k] = v end end
  local function style(key, face_, px, bold, italic)
    local font_name = "md_" .. face_:gsub("%W", "") .. px .. (bold and "b" or "") .. (italic and "i" or "")
    if not font.exists(font_name) then font.define(font_name, face_, px, bold, italic) end
    return font_name, px
  end
  local blocks = menu.markdown_parse(src)
  local handle = { names = {}, bottom = y, ready = false }
  local function build()
  for i, b in ipairs(blocks) do
    local font_name, px, color, bx, bw, text = nil, size, colors[b.kind] or colors.p, x, w, b.text
    if b.kind == "h1" then font_name, px = style("h1", face, math.floor(size * 1.8), true)
    elseif b.kind == "h2" then font_name, px = style("h2", face, math.floor(size * 1.4), true)
    elseif b.kind == "h3" then font_name, px = style("h3", face, math.floor(size * 1.15), true)
    elseif b.kind == "code" then font_name, px = style("code", "Consolas", math.max(size - 2, 8))
    elseif b.kind == "quote" then font_name, px = style("quote", face, size, false, true) bx, bw = x + indent, w - indent
    elseif b.kind == "li" then
      font_name, px = style("li", face, size) bx, bw = x + indent, w - indent
      text = (b.number and (b.number .. ". ") or "\u{2022} ") .. text
    elseif b.kind == "hr" then font_name, px = style("hr", face, size) text = string.rep("\u{2500}", math.max(4, w // math.max(px // 2, 4)))
    else font_name, px = style("p", face, size, b.bold, b.italic) end
    local lines = math.max(1, math.ceil(#text * px * 0.55 / math.max(bw, 40)))
    if b.kind == "code" then lines = select(2, text:gsub("\n", "")) + 1 end
    local id = name .. "_" .. i
    local ok = menu.add_text(page, id, { x = bx, y = y, w = bw, h = math.ceil(lines * px * 1.5) + 4, font = font_name,
      color = color, multiline = true, align = "left", valign = "top", text = text })
    if not ok then log("menu.markdown: could not add '" .. id .. "' on page '" .. page .. "' (name taken, or the font is missing)") return false end
    handle.names[#handle.names + 1] = id
    local measured = raw_host("menu_text_height", page, id)
    local height = (math.type(measured) ~= nil and measured > 0) and measured or math.ceil(lines * px * 1.3)
    y = y + height + gap
    handle.bottom = y
  end
  handle.ready = true
  return true
  end
  -- menu.open only queues the page: lay the text out as soon as it is really open (tries for about 3 s).
  local tries = 0
  local function attempt()
    if menu.is_open(page) then build()
    elseif tries < 60 then tries = tries + 1 ui.after(50, attempt)
    else log("menu.markdown: page '" .. page .. "' never opened, no text was added") end
  end
  attempt()
  function handle.hide(shown) for _, id in ipairs(handle.names) do menu.show(page, id, shown == true) end end
  return handle
end

-- Vector graphics -----------------------------------------------------------------------------------
-- menu.vector(page, name, shape [, { x, y, w, h, color }])  ->  handle { move(x, y), show(bool), remove(), x, y, ready }
-- object.vector(object, shape [, { x, y, w, h, color, page }])  ->  the same handle; the picture follows the object
-- shape is one of:
--   a name of the library ("star", "heart", "arrow", "cross", "check", "triangle", "circle", "square") or of your own
--     vector.define("flag", { ... });  vector.shapes() lists all names
--   a path to an .svg file in modloader.bnd ("docs/logo.svg") or SVG text
--   a table: { viewBox = {0, 0, 100, 100}, fill = "#f0c040", stroke = {128, 80, 16}, width = 3,
--              { "rect", x = 0, y = 0, w = 40, h = 20 }, { "circle", cx = 50, cy = 50, r = 30 },
--              { "polygon", points = { {0, 0}, {40, 0}, {20, 30} }, fill = "#e03050" },
--              { "path", d = "M0 0 L10 0 C 20 0 20 10 10 10 Z" }, { "line", x1 = 0, y1 = 0, x2 = 50, y2 = 50, stroke = "red" } }
-- x, y = the top-left corner on the page (for object.vector: shift from the object's place on the screen); w or h
-- scale the picture to that size; color repaints every filled part in one colour ({ r, g, b } or "#rrggbb").
-- A menu page must be open (menu.vector waits a moment if it was just opened). object.vector draws on the page
-- opts.page (default "vector_overlay", opened from dialogs/overlay.xml, an empty dialog like the example's).
vector = {}
function vector.define(name, shape) return require("draw").define(name, shape) end
function vector.shapes() return require("draw").shapes() end
local function when_open(page, what, fn)
  local tries = 0
  local function attempt()
    if menu.is_open(page) then fn()
    elseif tries < 60 then tries = tries + 1 ui.after(50, attempt)
    else log(what .. ": page '" .. page .. "' never opened, nothing was drawn") end
  end
  attempt()
end
function menu.vector(page, name, shape, opts)
  text_arg(page, "menu.vector: page name") text_arg(name, "menu.vector: picture name")
  if shape == nil then error("menu.vector: give a shape (library name, .svg path, svg text or a table)", 2) end
  opts = opts or {}
  local h = { page = page, name = name, x = opts.x or 0, y = opts.y or 0, ready = false, hidden = false }
  local what = "menu.vector('" .. page .. "', '" .. name .. "')"
  when_open(page, what, function()
    if h.removed then return end
    local ok, err = pcall(function()
      require("draw").shape(page, name, shape, { x = h.x, y = h.y, w = opts.w, h = opts.h, color = opts.color })
    end)
    if not ok then log(what .. ": " .. tostring(err)) return end
    h.ready = true
    if h.hidden then require("draw").show(page, name, false) end
  end)
  function h.move(x, y) h.x, h.y = x, y if h.ready then require("draw").move(page, name, x, y) end return h end
  function h.show(visible) h.hidden = visible == false if h.ready then require("draw").show(page, name, visible ~= false) end return h end
  function h.remove() h.removed = true if h.ready then require("draw").remove(page, name) h.ready = false end end
  return h
end

font = font or {}
function font.list()
  local out = {}
  for line in tostring(raw_host("font_list", "") or ""):gmatch("[^\n]+") do out[#out + 1] = line end
  return out
end
function font.exists(name) text_arg(name, "font.exists: font name") return raw_host("font_exists", "", name) == true end
function font.define(name, face, size, bold, slanted)
  text_arg(name, "font.define: font name") text_arg(face, "font.define: face")
  if math.type(size) == nil then error("font.define: size must be a number", 2) end
  return raw_host("font_define", "", name, face, math.floor(size), bold == true, slanted == true) == true
end
function menu.show(page, element, visible)
  text_arg(page, "menu.show: page name") text_arg(element, "menu.show: element name")
  return raw_host("menu_show", page, element, visible ~= false) == true
end
function menu.hide(page, element) return menu.show(page, element, false) end
function menu.move(page, element, x, y)
  text_arg(page, "menu.move: page name") text_arg(element, "menu.move: element name")
  if math.type(x) == nil or math.type(y) == nil then error("menu.move: x and y must be numbers", 2) end
  return raw_host("menu_move", page, element, math.floor(x), math.floor(y)) == true
end
-- Position of an element (or of the whole page when element is nil), or nil.
function menu.pos(page, element)
  text_arg(page, "menu.pos: page name")
  if element ~= nil then text_arg(element, "menu.pos: element name") end
  local x, y = raw_host("menu_x", page, element or ""), raw_host("menu_y", page, element or "")
  if math.type(x) == nil or math.type(y) == nil then return nil end
  return x, y
end
-- Start screen (menu state 0, page "splash"): leave it now, as a key press would.
-- on("splash_leave", function(how) return false end) keeps it up; how = "key" or "click".
function menu.splash_continue() return raw_host("menu_splash_continue") == true end
-- In-game console settings.
console = {}
-- Show the script log in the console (on by default). Console lines and their results always show.
function console.echo(on) return raw_host("console_echo", on ~= false) == true end
function console.clear() return raw_host("console_clear") == true end
-- Characters per console line before wrapping (0 = from the field width, 7 pixels a character).
function console.width(chars)
  if math.type(chars) == nil or chars < 0 or chars > 400 then error("console.width: characters 0..400", 2) end
  return raw_host("console_width", math.floor(chars)) == true
end
-- Move the whole page (its click area moves with it).
function menu.place(page, x, y)
  text_arg(page, "menu.place: page name")
  if math.type(x) == nil or math.type(y) == nil then error("menu.place: x and y must be numbers", 2) end
  return raw_host("menu_place", page, math.floor(x), math.floor(y)) == true
end
-- Animations: opts = { time = ms, type = "loop"|"oneshot"|"pingpong", play = bool, frame = n }
local anim_keys = { "time", "type", "frame", "play" }
function menu.anim(page, element, opts)
  text_arg(page, "menu.anim: page name") text_arg(element, "menu.anim: animation name")
  if type(opts) ~= "table" then error("menu.anim(page, animation, { time=, type=, play=, frame= }) expected", 2) end
  for key in pairs(opts) do
    if key ~= "time" and key ~= "type" and key ~= "frame" and key ~= "play" then
      error("menu.anim: unknown option '" .. tostring(key) .. "'", 2)
    end
  end
  local ok = true
  for _, key in ipairs(anim_keys) do
    local value = opts[key]
    if value ~= nil then
      if (key == "time" or key == "frame") and math.type(value) == "float" then value = math.floor(value) end
      if raw_host("menu_anim", page, element, key, value) ~= true then ok = false end
    end
  end
  return ok
end
function menu.play(page, element) return menu.anim(page, element, { play = true }) end
function menu.stop(page, element) return menu.anim(page, element, { play = false }) end
function menu.frame(page, element)
  text_arg(page, "menu.frame: page name") text_arg(element, "menu.frame: animation name")
  return raw_host("menu_frame", page, element), raw_host("menu_frames", page, element)
end
-- Sliders (<progressbar>): menu.value(page, slider [, v]) reads or sets the value; menu.range(page, slider [, min, max, steps])
-- reads (min, max, steps) or sets them. A drag by the mouse sends menu.on(page, slider, fn, "change").
function menu.value(page, element, v)
  text_arg(page, "menu.value: page name") text_arg(element, "menu.value: slider name")
  if v == nil then return raw_host("menu_value", page, element) end
  if math.type(v) == nil then error("menu.value: the value must be a number", 2) end
  return raw_host("menu_set_value", page, element, math.floor(v)) == true
end
-- Input fields (<editcontrol>): menu.edit(page, field) reads the typed text, menu.edit(page, field, "text") replaces it.
function menu.edit(page, element, text)
  text_arg(page, "menu.edit: page name") text_arg(element, "menu.edit: field name")
  if text == nil then return raw_host("console_edit_get", page, element) end
  if type(text) ~= "string" then error("menu.edit: the text must be a string", 2) end
  return raw_host("console_edit_set", page, element, text) == true
end
-- Level buttons (<levelbutton>): menu.level(page, button [, state]) reads or sets the state:
-- "disabled", "playable", "finished" or "perfect" (the picture and whether it reacts follow the state).
local level_states = { disabled = 0, playable = 2, finished = 3, perfect = 4 }
local level_names = { [0] = "disabled", [1] = "disabled", [2] = "playable", [3] = "finished", [4] = "perfect" }
function menu.level(page, element, state)
  text_arg(page, "menu.level: page name") text_arg(element, "menu.level: button name")
  if state == nil then local n = raw_host("menu_level", page, element) return n ~= nil and (level_names[n] or n) or nil end
  if level_states[state] == nil then error("menu.level: the state must be \"disabled\", \"playable\", \"finished\" or \"perfect\"", 2) end
  return raw_host("menu_set_level", page, element, level_states[state]) == true
end
function menu.range(page, element, lo, hi, steps)
  text_arg(page, "menu.range: page name") text_arg(element, "menu.range: slider name")
  if lo == nil then return raw_host("menu_limit", page, element, "min"), raw_host("menu_limit", page, element, "max"), raw_host("menu_limit", page, element, "steps") end
  if math.type(lo) == nil or math.type(hi) == nil or (steps ~= nil and math.type(steps) == nil) then error("menu.range: min, max and steps must be numbers", 2) end
  return raw_host("menu_set_range", page, element, math.floor(lo), math.floor(hi), math.floor(steps or 0)) == true
end
-- Draw a button's graphic at x, y of the page while its hit area stays; no x, y = back to normal.
function menu.draw(page, button, x, y)
  text_arg(page, "menu.draw: page name") text_arg(button, "menu.draw: button name")
  if x == nil and y == nil then return raw_host("menu_draw", page, button) == true end
  if math.type(x) == nil or math.type(y) == nil then error("menu.draw: x and y must be numbers", 2) end
  return raw_host("menu_draw", page, button, math.floor(x), math.floor(y)) == true
end
function menu.on(page, button, fn, kind)
  text_arg(page, "menu.on: page name")
  if button ~= nil and type(button) ~= "string" then error("menu.on: button must be text or nil", 2) end
  if type(fn) ~= "function" then error("menu.on(page, button, function [, kind]) expected", 2) end
  kind = kind or "click"
  local frame_kind = type(kind) == "string" and kind:match("^frame:[%w_]+$") ~= nil
  if not kinds[kind] and not frame_kind then error("menu.on: unknown kind '" .. tostring(kind) .. "'", 2) end
  return on("menu_event", function(p, b, k)
    if p == page and k == kind and (button == nil or b == button) then return fn(b, p, k) end
  end)
end

)LUA" R"LUA(
-- cursors -----------------------------------------------------------------
cursor = {}
-- A cursor with its own picture (BMP or TGA under data\ or in modloader.bnd); hot = the pointing pixel.
function cursor.define(name, file, hot_x, hot_y)
  if type(name) ~= "string" or name == "" then error("cursor.define: cursor name must be text", 2) end
  if type(file) ~= "string" or file == "" then error("cursor.define: file must be text", 2) end
  hot_x, hot_y = hot_x or 0, hot_y or 0
  if math.type(hot_x) == nil or math.type(hot_y) == nil then error("cursor.define: hot spot must be numbers", 2) end
  return raw_host("cursor_define", name, file, math.floor(hot_x), math.floor(hot_y)) == true
end

-- game requests ---------------------------------------------------------
function game.start_level(name)
  if type(name) ~= "string" or name == "" then error("game.start_level: level name must be text", 2) end
  return raw_host("game_start_level", name) == true
end
function game.options() return raw_host("game_options") == true end
function game.quit() return raw_host("game_quit") == true end
-- game.logicfps()    the logic ticks per second now (stock 12; a tick is 1000/fps ms)
-- game.logicfps(24)  change it, 1..96 (what the speed_inc / speed_dec keys do). wait / after / every count ticks, so they follow.
function game.logicfps(n)
  if n == nil then return raw_host("game_logicfps") end
  if math.type(n) == nil or n ~= n or n < 1 or n > 96 then error("game.logicfps: the rate must be a number from 1 to 96", 2) end
  return raw_host("game_logicfps", math.floor(n))
end

-- cutscenes ---------------------------------------------------------------
-- Declared in dialogs/cutscenes.xml; the game plays the ones tied to events by itself.
cutscene = {}
local scene_run
local do_scene_music, restore_scene_music
-- Video/frames are synchronous. Lua scenes return acceptance and call on_done on completion.
function cutscene.play(name, opts)
  text_arg(name, "cutscene.play: cutscene name")
  local before = scene_run
  local played = raw_host("cutscene_play", name) == true
  local done = type(opts) == "table" and opts.on_done
  if type(done) == "function" then
    if played and scene_run and scene_run ~= before and scene_run.name == name then
      scene_run.play_done = done
    else
      done(played)
    end
  end
  return played
end
-- Plays every cutscene declared for an event such as "menu.start" or "level.win"; returns how many are declared.
function cutscene.fire(event)
  text_arg(event, "cutscene.fire: event name")
  local n = raw_host("cutscene_fire", event, level or "")
  return math.type(n) and math.floor(n) or 0
end
function cutscene.seen(name) text_arg(name, "cutscene.seen: cutscene name") return raw_host("cutscene_seen", name) == true end
-- Forget that a once="true" cutscene was shown; no name = forget all.
function cutscene.reset(name)
  if name ~= nil and type(name) ~= "string" then error("cutscene.reset: name must be text or nil", 2) end
  return raw_host("cutscene_reset", name or "") == true
end
function cutscene.list()
  local out = {}
  for name in tostring(raw_host("cutscene_list") or ""):gmatch("[^%c]+") do out[#out + 1] = name end
  return out
end

-- UI time drives the script; actor operations are submitted to a real World tick.
local function scene_cancel_wait(s)
  if s.ui_wait then ui.cancel(s.ui_wait) s.ui_wait = nil end
  if s.world_wait then cancel(s.world_wait) s.world_wait = nil end
  if s.world_timeout then ui.cancel(s.world_timeout) s.world_timeout = nil end
end
local function scene_finish(s, outcome)
  if scene_run ~= s then return end
  scene_cancel_wait(s)
  if s.keys then off(s.keys) end
  raw_host("input_scene_capture", false, false)
  if s.title then menu.close("_title") end
  if s.speaker then pcall(bubble.hide, s.speaker) end
  scene_run = nil
  if restore_scene_music then restore_scene_music(s, outcome) end
  local played = outcome == "finished" or outcome == "skipped"
  if s.native and played then raw_host("cutscene_scene_done", s.name) end
  s.failed = outcome == "failed"
  if outcome ~= "level_end" and outcome ~= "reload" then
    if s.on_done then pcall(s.on_done, outcome == "skipped", outcome) end
    if s.play_done then pcall(s.play_done, played, outcome == "skipped", outcome) end
  end
end
local function scene_wake(s, ...)
  if scene_run ~= s or coroutine.status(s.co) ~= "suspended" then return end
  local ok, err = coroutine.resume(s.co, ...)
  if not ok then
    raw_log("cutscene '" .. s.name .. "' failed: " .. tostring(err))
    scene_finish(s, "failed")
  elseif coroutine.status(s.co) == "dead" then
    scene_finish(s, s.skipped and "skipped" or "finished")
  end
end
local function scene_sleep(s, ms)
  if s.skipped or ms <= 0 then return end
  s.ui_wait = ui.after(ms, function() s.ui_wait = nil scene_wake(s) end)
  coroutine.yield()
end
local function scene_until(s, cond, limit_ms)
  local deadline = ui.time() + math.max(0, limit_ms)
  while not s.skipped do
    if cond() then return true end
    local left = deadline - ui.time()
    if left <= 0 then break end
    scene_sleep(s, math.min(50, left))
  end
  return false
end
local function scene_world(s, fn, deadline)
  if s.skipped or not level then return nil end
  local which = level
  s.world_wait = after(0, function()
    s.world_wait = nil
    if scene_run ~= s or level ~= which then return end
    if s.world_timeout then ui.cancel(s.world_timeout) s.world_timeout = nil end
    local r = pack(pcall(fn))
    scene_wake(s, unpack(r, 1, r.n))
  end)
  -- A level can also be paused or never reach its next tick. Do not deadlock the scene.
  s.world_timeout = ui.after(math.max(0, (deadline or ui.time() + 2000) - ui.time()), function()
    s.world_timeout = nil
    if s.world_wait then cancel(s.world_wait) s.world_wait = nil end
    scene_wake(s)
  end)
  local ok, result = coroutine.yield()
  if ok == false then error(result, 0) end
  return result
end
local function scene_steps(s)
  local c = {}
  function c.skipped() return s.skipped == true end
  function c.wait(sec) scene_sleep(s, math.floor((tonumber(sec) or 0) * 1000)) end
  function c.wait_until(fn, sec) return scene_until(s, fn, math.floor((tonumber(sec) or 30) * 1000)) end
  function c.say(who, text, sec)
    local ms = math.floor((tonumber(sec) or (1.2 + 0.06 * #tostring(text))) * 1000)
    if not s.skipped then
      if bubble.say(who, tostring(text), { time = ms }) then s.speaker = who end
      scene_sleep(s, ms)
      if s.skipped and s.speaker then pcall(bubble.hide, s.speaker) end
      s.speaker = nil
    end
  end
  function c.dialog(lines) for _, l in ipairs(lines) do c.say(l[1], l[2], l[3]) end end
  local function move(submit, arrived)
    local deadline = ui.time() + 20000
    if not scene_world(s, submit, deadline) then return false end
    return scene_until(s, function() return scene_world(s, arrived, deadline) end, deadline - ui.time())
  end
  function c.move(who, room, x, y, run)
    return move(function() return actor.walk(who, room, x, y, run) end, function()
      local px, py = actor.pos(who)
      return actor.room(who) == room and px and py and math.abs(px - x) < 14 and math.abs(py - y) < 14
    end)
  end
  function c.go(who, object, run)
    return move(function() return actor.go(who, object, run) end,
                function() return actor.room(who) ~= nil and not actor.busy(who) end)
  end
  function c.anim(who, name, sec)
    if not scene_world(s, function() return actor.play(who, name) end) then return false end
    scene_sleep(s, math.floor((tonumber(sec) or 0) * 1000))
    return true
  end
  function c.hide(name) object.effect(name, { alpha = 0 }) end
  function c.show(name) object.effect(name, nil) end
  function c.camera_to(x, y, sec, ease) camera.move_to(x, y, math.floor((tonumber(sec) or 1) * 48), ease) scene_sleep(s, math.floor((tonumber(sec) or 1) * 1000)) end
  function c.camera_follow(who) camera.follow(who) end
  function c.camera_release() camera.release() end
  local function fade(out, sec)
    local ms = math.floor((tonumber(sec) or 0.5) * 1000)
    local done = false
    local start = out and screen.fade_out or screen.fade_in
    start(ms, function() done = true end)
    c.wait_until(function() return done end, sec and sec + 2 or 3)
  end
  function c.fade_out(sec) fade(true, sec) end
  function c.fade_in(sec) fade(false, sec) end
  function c.title(text, sec)
    if not s.skipped and menu.open("_title", "dialogs/screen_fade.xml") then
      s.title = true
      menu.add_text("_title", "t", { x = 0, y = 230, w = 800, h = 60, text = tostring(text), align = "center", multiline = true })
      scene_sleep(s, math.floor((tonumber(sec) or 3) * 1000))
      menu.close("_title")
      s.title = nil
    end
  end
  function c.sound(file, volume) if not s.skipped then return sound.play(file, volume) end end
  function c.music(file, fade_ms)
    if s.skipped then return false end
    if not level then return music.play(file, fade_ms) end
    return scene_world(s, function() return do_scene_music(s, file, fade_ms) end) == true
  end
  function c.play(name) if not s.skipped then return cutscene.play(name) end end
  return c
end
function cutscene.running() return scene_run ~= nil end
function cutscene.skip()
  local s = scene_run
  if s and s.skippable then
    s.skipped = true
    scene_cancel_wait(s)
    scene_wake(s)
  end
end
-- Starts a scene script; returns false when one is already running or the file is missing/broken.
local function start_scene(name, opts, native)
  opts = opts or {}
  if scene_run then return false end
  local file = tostring(opts.file or "")
  if file == "" then file = name end
  if not file:match("^[%w_%-/]+$") or file:find("//", 1, true) then raw_log("cutscene '" .. name .. "': bad scene file name '" .. file .. "'") return false end
  local path = "scripts/cutscenes/" .. file .. ".lua"
  local src = raw_read(path)
  if not src then raw_log("cutscene '" .. name .. "': " .. path .. " is not in modloader.bnd") return false end
  local chunk, err = rawload(src, "@" .. path, "t", _G)
  if not chunk then raw_log("cutscene '" .. name .. "': " .. tostring(err)) return false end
  local ok, body = pcall(chunk)
  if not ok or type(body) ~= "function" then raw_log("cutscene '" .. name .. "': " .. path .. " must end with: return function(c) ... end") return false end
  local s = { name = name, skippable = opts.skippable ~= false, live = opts.live == true,
              native = native, on_done = opts.on_done }
  scene_run = s
  raw_host("input_scene_capture", not s.live, s.skippable)
  if s.skippable then s.keys = on("key_down", function(k) if k == "escape" then cutscene.skip() end end) end
  s.co = coroutine.create(function() body(scene_steps(s)) end)
  scene_wake(s)
  return not s.failed
end
function cutscene.run_scene(name, opts) return start_scene(name, opts, false) end
on("cutscene_scene", function(name, file, live, skippable)
  return start_scene(name, { file = file, live = live, skippable = skippable }, true)
end)
on("cutscene_cancel", function() if scene_run then scene_finish(scene_run, "reload") end end)

-- actors and objects ---------------------------------------------------
actor = {}
object = {}
local function name_arg(value, what)
  if type(value) ~= "string" or value == "" then error(what .. " must be text", 3) end
end
function actor.room(name) name_arg(name, "actor.room: actor name") return raw_host("actor_room", name) end
function actor.pos(name)
  name_arg(name, "actor.pos: actor name")
  return raw_host("actor_x", name), raw_host("actor_y", name)
end
function actor.anim(name) name_arg(name, "actor.anim: actor name") return raw_host("actor_anim", name) end
function actor.using(name) name_arg(name, "actor.using: actor name") return raw_host("actor_using", name) end
function actor.busy(name) name_arg(name, "actor.busy: actor name") return raw_host("actor_busy", name) == true end
-- The actors of the level running now (level code only), sorted.
function actor.list()
  local s = raw_host("actor_list", "*")
  local list = {}
  if type(s) == "string" then for n in s:gmatch("[^\n]+") do list[#list + 1] = n end end
  table.sort(list)
  return list
end
function actor.exists(name)
  name_arg(name, "actor.exists: actor name")
  for _, n in ipairs(actor.list()) do if n == name then return true end end
  return false
end
-- One table with everything known about an actor, or nil when there is no such actor.
function actor.info(name)
  name_arg(name, "actor.info: actor name")
  if not actor.exists(name) then return nil end
  local x, y = actor.pos(name)
  return { name = name, room = actor.room(name), x = x, y = y, using = actor.using(name), anim = actor.anim(name),
    busy = actor.busy(name), locked = raw_host("actor_locked", name) == true, puppet = actor.is_puppet(name), routine = raw_host("actor_path", name) == true }
end
function actor.walk(name, room, x, y, run)
  name_arg(name, "actor.walk: actor name") name_arg(room, "actor.walk: room name")
  if math.type(x) == nil or math.type(y) == nil then error("actor.walk(actor, room, x, y [, run]): x and y must be numbers", 2) end
  return raw_host("actor_walk", name, room, math.floor(x), math.floor(y), run == true) == true
end
function actor.go(name, target, run)
  name_arg(name, "actor.go: actor name") name_arg(target, "actor.go: object name")
  return raw_host("actor_go", name, target, run == true) == true
end
function actor.use(name, target, action, run)
  name_arg(name, "actor.use: actor name") name_arg(target, "actor.use: object name") name_arg(action, "actor.use: action name")
  return raw_host("actor_use", name, target, action, run == true) == true
end
-- An action of the actor on itself (shout, fear...), no walking.
function actor.act(name, action)
  name_arg(name, "actor.act: actor name") name_arg(action, "actor.act: action name")
  return raw_host("actor_use", name, name, action, false) == true
end
function actor.leave(name) name_arg(name, "actor.leave: actor name") return raw_host("actor_leave", name) == true end
function actor.stop(name) name_arg(name, "actor.stop: actor name") return raw_host("actor_stop", name) == true end
-- actor.play(name, animation [, { next =, done = }]) is defined with object.anim below.
-- Walk speed of one animation (<speed> in objects.xml): pixels a step, extra pixels for the
-- first step from standing, footstep noise. Each actor has its own table.
--   actor.speed("woody", "mg0") -> 7, 2, 1        actor.set_speed("woody", "mg0", 12)
function actor.speed(name, animation)
  name_arg(name, "actor.speed: actor name") name_arg(animation, "actor.speed: animation name")
  local s = raw_host("actor_speed", name, animation)
  if type(s) ~= "string" then return nil end
  local speed, start, noise = s:match("^(%-?%d+) (%-?%d+) (%-?%d+)$")
  return tonumber(speed), tonumber(start), tonumber(noise)
end
function actor.set_speed(name, animation, speed, start, noise)
  name_arg(name, "actor.set_speed: actor name") name_arg(animation, "actor.set_speed: animation name")
  if math.type(speed) == nil or speed < 1 then error("actor.set_speed: speed must be a number >= 1", 2) end
  for _, v in ipairs({ start or 0, noise or 0 }) do if math.type(v) == nil then error("actor.set_speed: start and noise must be numbers", 2) end end
  local parts = { tostring(math.floor(speed)), start and tostring(math.floor(start)) or "", noise and tostring(math.floor(noise)) or "" }
  return raw_host("actor_speed_set", name, animation, table.concat(parts, "\n")) == true
end
-- How the actor walks: "walk", "sneak", "run", "toilet", "bowling", "skate", "pie".
-- Setting a style the actor has no speeds for is refused.
local styles = { "walk", "sneak", "run", "toilet", "bowling", "skate", "pie" }
function actor.style(name, style)
  name_arg(name, "actor.style: actor name")
  if style == nil then
    local n = raw_host("actor_style", name)
    return math.type(n) and styles[n + 1] or nil
  end
  for i, s in ipairs(styles) do
    if s == style then return raw_host("actor_style_set", name, i - 1) == true end
  end
  error("actor.style: style must be walk, sneak, run, toilet, bowling, skate or pie", 2)
end
-- Fire a behavior trigger at an actor, as the game does; source = room or object name (default: its room).
function actor.trigger(name, behavior, source)
  name_arg(name, "actor.trigger: actor name") name_arg(behavior, "actor.trigger: behavior name")
  if source ~= nil then name_arg(source, "actor.trigger: source name") end
  if source then return raw_host("actor_trigger", name, behavior, source) == true end
  return raw_host("actor_trigger", name, behavior) == true
end
function actor.lock(name, on)
  name_arg(name, "actor.lock: actor name")
  return raw_host("actor_lock", name, on ~= false) == true
end
function actor.unlock(name) return actor.lock(name, false) end
-- A puppet moves only by script: orders from outside (clicks, other actors) and its own
-- reactions (triggers) are refused, and an actor that walks a neighbor_path.json routine
-- keeps the routine waiting where it is. actor.puppet(name, false) gives the actor back:
-- the routine continues from the step it was on. Ends with the level.
function actor.puppet(name, on)
  name_arg(name, "actor.puppet: actor name")
  return raw_host("actor_puppet", name, on ~= false) == true
end
function actor.is_puppet(name)
  name_arg(name, "actor.is_puppet: actor name")
  return raw_host("actor_puppeted", name) == true
end
-- Gives the player's clicks (and WASD) to another actor: the game keeps one "controlled actor"
-- name and every player order is aimed at it. The actor's own routine and reactions wait while it
-- is controlled. actor.control("woody") hands control back; it also ends with the level.
-- camera (default true) moves the game's view for neighbor and woody (the only two it knows).
-- Build 84 only; false when the actor is unknown or the build is not supported.
function actor.control(name, camera)
  name_arg(name, "actor.control: actor name")
  return raw_host("actor_control", name, camera ~= false) == true
end
-- Every actor has its own items (the game's inventory is kept per actor object).
-- actor.item("neighbor", "key") -> how many; actor.give("neighbor", "key", 2) adds, a negative
-- count takes away. Item names are the game's (the ones objects.xml and neighbor_path use).
function actor.item(name, item)
  name_arg(name, "actor.item: actor name") name_arg(item, "actor.item: item name")
  local n = raw_host("actor_item", name, item)
  return type(n) == "number" and n or 0
end
function actor.give(name, item, count)
  name_arg(name, "actor.give: actor name") name_arg(item, "actor.give: item name")
  if count == nil then count = 1 end
  if type(count) ~= "number" then error("actor.give: count must be a number", 2) end
  return raw_host("actor_give", name, item, math.floor(count)) == true
end
function actor.controlled()
  local n = raw_host("actor_controlled", "*")
  if type(n) == "string" and n ~= "" then return n end
  return nil
end
-- Short routes in Lua, for any actor of the level (level scripts; the route ends with the level).
--   actor.path("woody", { { go = "lir/sofa" }, { wait = 48 }, { use = "lir/tv", action = "use" },
--                         { walk = { "kit", 400, 420 } }, { act = "shout0" }, { play = "fear1", wait = 24 } },
--                 { loop = true, run = false, timeout = 1800, on_done = function(ok) end })
-- Each step is one verb: go (object), use (object + action), walk ({room, x, y}), act (action),
-- play (animation, then wait ticks), wait (ticks). A refused or timed-out step is skipped and logged;
-- a loop that fails 3 rounds in a row stops. A new route for the same actor replaces the old one.
local routes = {}
local route_verbs = { "go", "use", "walk", "act", "play", "wait", "door" }
local function route_step_check(step, i)
  if type(step) ~= "table" then error("actor.path: step " .. i .. " must be a table like { go = \"lir/sofa\" }", 3) end
  local verb
  for _, v in ipairs(route_verbs) do
    if step[v] ~= nil then
      if verb then error("actor.path: step " .. i .. " has two verbs (" .. verb .. ", " .. v .. "); one verb a step", 3) end
      verb = v
    end
  end
  if not verb then error("actor.path: step " .. i .. " needs one of go, use, walk, act, play, wait, door", 3) end
  if verb == "door" and not (type(step.door) == "string" and step.door:match("^[^/]+/[^/]+$")) then
    error("actor.path: step " .. i .. ": door = \"room/room\" expected, like \"lir/kit\"", 3)
  end
  if verb == "use" and type(step.action) ~= "string" then error("actor.path: step " .. i .. ": use needs action = \"...\"", 3) end
  if verb == "walk" and not (type(step.walk) == "table" and type(step.walk[1]) == "string"
      and math.type(step.walk[2]) and math.type(step.walk[3])) then
    error("actor.path: step " .. i .. ": walk = { room, x, y } expected", 3)
  end
  if verb == "wait" and math.type(step.wait) == nil then error("actor.path: step " .. i .. ": wait = ticks expected", 3) end
  return verb
end
function actor.path(name, steps, opts)
  name_arg(name, "actor.path: actor name")
  if type(steps) ~= "table" or #steps == 0 then error("actor.path(actor, { step, ... } [, opts]): a list of steps expected", 2) end
  opts = opts or {}
  local verbs = {}
  for i, step in ipairs(steps) do verbs[i] = route_step_check(step, i) end
  actor.path_stop(name)
  local route = { name = name, alive = true, done = false, ok = false }
  routes[name] = route
  route.handler = on("actor_done", function(who, kind, ok)
    if who == name and not route.in_door then route.done, route.ok = true, (ok ~= 0 and ok ~= false and ok ~= nil) end
  end)
  local limit = floor(tonumber(opts.timeout) or 1800)
  route.co = run(function()
    local failed_rounds = 0
    repeat
      local failed = 0
      for i, step in ipairs(steps) do
        if not route.alive then return end
        local verb, sent = verbs[i], true
        route.done, route.ok, route.step = false, false, i
        if verb == "wait" then wait(step.wait) sent = nil
        elseif verb == "go" then sent = actor.go(name, step.go, opts.run == true)
        elseif verb == "door" then
          route.in_door = true
          sent = actor.through(name, step.door, { run = opts.run == true, timeout = limit, on_done = function(ok) route.done, route.ok, route.in_door = true, ok, false end })
          if not sent then route.in_door = false end
        elseif verb == "use" then sent = actor.use(name, step.use, step.action, opts.run == true)
        elseif verb == "walk" then sent = actor.walk(name, step.walk[1], step.walk[2], step.walk[3], opts.run == true)
        elseif verb == "act" then sent = actor.act(name, step.act)
        elseif verb == "play" then sent = actor.play(name, step.play) wait(step.wait or 1) sent = nil end
        if sent == false then
          failed = failed + 1
          log("actor.path " .. name .. ": step " .. i .. " (" .. verb .. ") was refused, skipped")
          wait(12)
        elseif sent then
          local waited = 0
          while route.alive and not route.done and waited < limit do wait(6) waited = waited + 6 end
          if route.alive and not route.done then
            failed = failed + 1
            log("actor.path " .. name .. ": step " .. i .. " (" .. verb .. ") timed out after " .. limit .. " ticks, skipped")
          elseif route.alive and not route.ok then
            failed = failed + 1
            log("actor.path " .. name .. ": step " .. i .. " (" .. verb .. ") did not finish, skipped")
          end
        end
      end
      if failed == #steps then failed_rounds = failed_rounds + 1 else failed_rounds = 0 end
      if failed_rounds >= 3 then log("actor.path " .. name .. ": 3 rounds without a single finished step, route stopped") break end
    until not opts.loop or not route.alive
    if routes[name] == route then
      routes[name] = nil
      off(route.handler)
      if route.alive and opts.on_done then opts.on_done(failed_rounds < 3) end
    end
  end)
  return true
end
-- Through one door into the next room, with the door animations: actor.through("neighbor", "lir/kit" [, { run =, timeout = ticks, on_done = function(ok) end }]).
-- It is a "leave" on the paired door "kit/lir" of the next room: the game's own approach to a door of another room goes through
-- the door here ("enter", the transit), and then the "leave" animation plays there. (Sending "enter" yourself as well plays
-- the door animation twice, and a lone actor.use(.., door, "enter") leaves the actor hidden in the doorway.)
function actor.through(name, door, opts)
  name_arg(name, "actor.through: actor name") name_arg(door, "actor.through: door name")
  opts = opts or {}
  local from, to = door:match("^([^/]+)/([^/]+)$")
  if not from then error("actor.through(actor, \"room/room\"): a door name like \"lir/kit\" expected", 2) end
  local finished, handler = false, nil
  local function finish(ok)
    if finished then return end
    finished = true
    off(handler)
    if opts.on_done then opts.on_done(ok) end
  end
  handler = on("actor_done", function(who, kind, ok)
    if who == name and kind == "use" then finish(ok ~= 0 and ok ~= false and ok ~= nil) end
  end)
  if not actor.use(name, to .. "/" .. from, "leave", opts.run == true) then finished = true off(handler) return false end
  run(function()
    wait(floor(tonumber(opts.timeout) or 300))
    if not finished then log("actor.through " .. name .. ": " .. door .. " timed out") finish(false) end
  end)
  return true
end
function actor.path_stop(name)
  name_arg(name, "actor.path_stop: actor name")
  local route = routes[name]
  if not route then return false end
  route.alive = false
  routes[name] = nil
  off(route.handler)
  return true
end
-- Names of the actors that walk a Lua route now.
function actor.paths()
  local out = {}
  for name in pairs(routes) do out[#out + 1] = name end
  table.sort(out)
  return out
end
-- Flags: <flag> and <scriptflag> of the object in objects.xml, plus flags set by scripts.
local extra_flags = {}
function object.flags(name)
  name_arg(name, "object.flags: object name")
  local out, seen = {}, {}
  local text = raw_host("object_flags", name)
  if type(text) == "string" then
    for flag in text:gmatch("[^,]+") do if not seen[flag] then seen[flag] = true out[#out + 1] = flag end end
  end
  for flag, on in pairs(extra_flags[name] or {}) do
    if on and not seen[flag] then seen[flag] = true out[#out + 1] = flag
    elseif not on and seen[flag] then
      for i = #out, 1, -1 do if out[i] == flag then table.remove(out, i) end end
    end
  end
  return out
end
function object.has_flag(name, flag)
  name_arg(name, "object.has_flag: object name") name_arg(flag, "object.has_flag: flag name")
  for _, f in ipairs(object.flags(name)) do if f == flag then return true end end
  return false
end
-- Script-side change; it lasts until the scripts are reloaded and does not alter the game's own flags.
function object.set_flag(name, flag, on)
  name_arg(name, "object.set_flag: object name") name_arg(flag, "object.set_flag: flag name")
  extra_flags[name] = extra_flags[name] or {}
  extra_flags[name][flag] = on ~= false
end
function object.exists(name) name_arg(name, "object.exists: object name") return raw_host("object_exists", name) == true end
-- Names of a level's objects, doors and actors as its objects.xml declares them
-- (the level running now, or another one the game has loaded in this session).
local names_cache = {}
function object.list(level_name)
  if level_name ~= nil then name_arg(level_name, "object.list: level name") end
  local key = level_name or game.level or "*"
  if names_cache[key] and names_cache[key].at == ticks then return names_cache[key].list end
  local s = raw_host("object_names", level_name or "")
  local list = {}
  if type(s) == "string" then for n in s:gmatch("[^\n]+") do list[#list + 1] = n end end
  table.sort(list)
  names_cache[key] = { list = list, at = ticks }
  return list
end
local vector_serial = 0
function object.vector(obj, shape, opts)
  name_arg(obj, "object.vector: object name")
  opts = opts or {}
  local page = opts.page or "vector_overlay"
  if not opts.page and not menu.is_open(page) then
    if menu.open(page, "dialogs/overlay.xml") then when_open(page, "object.vector", function() menu.hide(page, "anchor") end) end
  end
  vector_serial = vector_serial + 1
  local ox, oy = opts.x or 0, opts.y or 0
  local h = menu.vector(page, "obj" .. vector_serial .. "_" .. obj, shape, { x = ox, y = oy, w = opts.w, h = opts.h, color = opts.color })
  local timer
  local function follow()
    local sx, sy = camera.screen(obj)
    if sx then h.move(sx + ox, sy + oy) end
  end
  follow()
  timer = every(1, follow)
  local remove = h.remove
  function h.remove() if timer then off(timer) timer = nil end remove() end
  on("level_end", function() if timer then h.remove() end end)
  return h
end
-- Objects during play (level code only, like actor.*).
function object.room(name) name_arg(name, "object.room: object name") return raw_host("object_room", name) end
function object.pos(name)
  name_arg(name, "object.pos: object name")
  return raw_host("object_x", name), raw_host("object_y", name)
end
-- Shift from where objects.xml draws it (most objects sit at 0/0); the picture,
-- animation offsets and approach points all move with it.
function object.move(name, x, y)
  name_arg(name, "object.move: object name")
  if math.type(x) == nil or math.type(y) == nil then error("object.move: x and y must be numbers", 2) end
  return raw_host("object_move", name, math.floor(x), math.floor(y)) == true
end
-- Put an object into a room (also a removed one); show = false places it hidden.
function object.place(name, room, show)
  name_arg(name, "object.place: object name") name_arg(room, "object.place: room name")
  return raw_host("object_place", name, room, show ~= false) == true
end
function object.remove(name) name_arg(name, "object.remove: object name") return raw_host("object_remove", name) == true end
-- Swap an object for another one from objects.xml (as pranks do: lir/sofa -> lir/sofa_fartbag).
function object.replace(from, to)
  name_arg(from, "object.replace: object name") name_arg(to, "object.replace: new object name")
  return raw_host("object_replace", from, to) == true
end
-- The game's object state (the same one neighbor_path.json sets with object-state).
function object.state(name, value)
  name_arg(name, "object.state: object name") name_arg(value, "object.state: state name")
  return raw_host("object_state", name, value) == true
end
-- The game's own objects.xml flags, live: read with two arguments, change with a third.
--   object.game_flag("lir/sofa", "hideout") -> true/false;  object.game_flag("lir/sofa", "hideout", true)
-- The game asks them at the moment it decides (use, hide, open), so a change works from then on.
local game_flags = { container = true, hideout = true, singleuse = true, neighbor_hideout = true,
                     doorup = true, doordown = true, doorleft = true, doorright = true }
function object.game_flag(name, flag, on)
  name_arg(name, "object.game_flag: object name")
  if not game_flags[flag] then
    error("object.game_flag: flag must be container, hideout, singleuse, neighbor_hideout, doorup, doordown, doorleft or doorright", 2)
  end
  if on == nil then return raw_host("object_flag", name, flag) end
  if type(on) ~= "boolean" then error("object.game_flag: the new value must be true or false", 2) end
  return raw_host("object_flag_set", name, flag, on) == true
end
-- Move where an actor stands to use the object (room coordinates, like object.hotspot).
-- leave = true (default) also moves where it steps out ("<actor>_out"). Do not change it
-- while that actor is walking to or using the object: it would not count as arrived.
function object.set_hotspot(name, who, x, y, leave)
  name_arg(name, "object.set_hotspot: object name") name_arg(who, "object.set_hotspot: actor name")
  if math.type(x) == nil or math.type(y) == nil then error("object.set_hotspot: x and y must be numbers", 2) end
  return raw_host("object_hotspot_set", name, who, math.floor(x), math.floor(y), leave ~= false) == true
end
-- Where an actor stands to use the object (room coordinates, shift included), or nil.
function object.hotspot(name, who)
  name_arg(name, "object.hotspot: object name") name_arg(who, "object.hotspot: actor name")
  local x, y = raw_host("object_hx", name, who), raw_host("object_hy", name, who)
  if math.type(x) == nil then return nil end
  return x, y
end
-- The object is hooked to an actor: every tick its shift (the offset added to its
-- gfxdata/anims picture, hotspots included) moves by exactly as much as the actor
-- moved, so the picture keeps its place relative to the actor; dx, dy move it
-- once more on top. When the actor goes into another room the object is put into
-- that room and keeps the same place next to the actor (positions are room
-- coordinates on both sides). mode = "snap" instead brings the object's approach
-- point for that actor onto the actor (plus dx, dy).
local following = {}
local object_tweens = {}             -- object.tween, below; following and tweening an object exclude each other
function object.follow(name, who, dx, dy, mode)
  name_arg(name, "object.follow: object name") name_arg(who, "object.follow: actor name")
  dx, dy = dx or 0, dy or 0
  if math.type(dx) == nil or math.type(dy) == nil then error("object.follow: dx and dy must be numbers", 2) end
  if mode ~= nil and mode ~= true and mode ~= "keep" and mode ~= "snap" then error("object.follow: mode must be \"keep\" or \"snap\"", 2) end
  local sx, sy = object.pos(name)
  local ax, ay = actor.pos(who)
  if math.type(sx) == nil or math.type(ax) == nil then return false end
  if following[name] then off(following[name].id) end
  if object_tweens[name] and object_tweens[name].moves then object_tweens[name] = nil end
  local f = { who = who }
  local hx, hy
  if mode == "snap" then hx, hy = object.hotspot(name, who) end
  if hx then
    f.bx, f.by = sx - hx + dx, sy - hy + dy        -- the approach point lands on the actor
  else
    f.bx, f.by = sx - ax + dx, sy - ay + dy        -- shift - actor position stays constant: the offset moves with the actor
  end
  f.id = every(1, function()
    local room = actor.room(who)
    if not room then return end                      -- in a doorway: wait where it is
    local x, y = actor.pos(who)
    if not x then return end
    if object.room(name) ~= room then object.place(name, room) end
    object.move(name, x + f.bx, y + f.by)
  end)
  following[name] = f
  return true
end
function object.unfollow(name)
  if not following[name] then return false end
  off(following[name].id)
  following[name] = nil
  return true
end
function object.following(name) return following[name] and following[name].who or nil end

-- scripted actions -------------------------------------------------------
-- action.define adds an ordinary <action> to an object while the game reads
-- objects.xml; the script then decides what the action does (action.on).
action = {}
local function ident(value, what, optional)
  if value == nil and optional then return "" end
  if type(value) ~= "string" or #value > 64 or not value:match("^[%w_/%.%-]+$") then
    error("action.define: " .. what .. " must be a name of letters, digits, _ / . -", 3)
  end
  return value
end
function action.define(def)
  if type(def) ~= "table" then error("action.define{ object = ..., name = ... } expected", 2) end
  if scope ~= "global" then
    error("action.define works only in init.lua: a level reads objects.xml before its level script runs", 2)
  end
  local name = ident(def.name or "use", "name")
  local time = def.time or "auto"
  if time ~= "auto" then
    if math.type(time) == nil or time < 1 or time > 999999 then error("action.define: time must be \"auto\" or ticks 1..999999", 2) end
    time = tostring(math.floor(time))
  end
  local noise = def.noise or 0
  if math.type(noise) == nil or noise < 0 or noise > 1000 then error("action.define: noise must be 0..1000", 2) end
  if def.click and name ~= "use" then error("action.define: click = true needs name = \"use\"", 2) end
  -- attrs: own XML attributes of the action, for example behavior/behavioractor or values the script reads back.
  local extra = {}
  if def.attrs ~= nil then
    if type(def.attrs) ~= "table" then error("action.define: attrs must be a table of name = value", 2) end
    for k, v in pairs(def.attrs) do
      if type(k) ~= "string" or not k:match("^[%a_][%w_]*$") or #k > 32 then error("action.define: attrs name '" .. tostring(k) .. "' must be letters, digits, _", 2) end
      if type(v) == "number" then v = tostring(v) end
      if type(v) ~= "string" or #v > 128 or v:find("[%c\"<>&|=\128-\255]") then error("action.define: attrs." .. k .. " must be plain text without \" < > & | =", 2) end
      extra[#extra + 1] = k .. "=" .. v
    end
    table.sort(extra)
  end
  return raw_host("action_define", ident(def.object, "object"), name, ident(def.actor or "woody", "actor"),
    ident(def.level, "level", true), ident(def.anim, "anim", true), ident(def.next_anim, "next_anim", true),
    ident(def.obj_anim, "obj_anim", true), ident(def.obj_next_anim, "obj_next_anim", true),
    time, table.concat(extra, "|"), math.floor(noise), def.click == true) == true
end
-- kind "start" (default): the actor begins the action; return false to cancel it.
-- kind "done": the action has finished (not sent when it was interrupted or cancelled).
-- object or name nil = any. fn(actor, object, action).
function action.on(object, name, fn, kind)
  if object ~= nil and type(object) ~= "string" then error("action.on: object must be text or nil", 2) end
  if name ~= nil and type(name) ~= "string" then error("action.on: action name must be text or nil", 2) end
  if type(fn) ~= "function" then error("action.on: handler function expected", 2) end
  kind = kind or "start"
  if kind ~= "start" and kind ~= "done" then error("action.on: kind must be \"start\" or \"done\"", 2) end
  return on(kind == "start" and "actor_action" or "action_done", function(who, target, act)
    if (object == nil or target == object) and (name == nil or act == name) then
      return fn(who, target, act, action.info(target, act, who) or {})
    end
  end)
end
-- XML attributes as a table (all of them, the game's own and any added by mods), or nil.
local function attributes(text)
  if type(text) ~= "string" then return nil end
  local out = {}
  for line in text:gmatch("[^\n]+") do
    local k, v = line:match("^([^=]+)=(.*)$")
    if k then out[k] = v end
  end
  return out
end
-- Attributes of <action> of an object in objects.xml; actor nil = the first actor with that action.
function action.info(object, name, who)
  name_arg(object, "action.info: object name") name_arg(name, "action.info: action name")
  if who ~= nil then name_arg(who, "action.info: actor name") end
  return attributes(raw_host("action_info", object, name, who or ""))
end

-- Names of the actions an object has in objects.xml for an actor (who nil = any actor).
function action.list(object, who)
  name_arg(object, "action.list: object name")
  if who ~= nil then name_arg(who, "action.list: actor name") end
  local s = raw_host("action_list", object, who or "")
  local list = {}
  if type(s) == "string" then for n in s:gmatch("[^\n]+") do list[#list + 1] = n end end
  table.sort(list)
  return list
end
-- While another actor is controlled (actor.control), a left click on an object makes that actor
-- use the object: a random action of it, picked for him. An object with both "enter" and "leave"
-- (a wardrobe) is entered by the first click; inside, each left click on it plays a random other
-- action (never enter or leave), a right click or a click elsewhere plays "leave". A left click on
-- Woody catches him (actor.catch_woody). filter(object, action) may return false to skip an action;
-- actor.click_use(false) switches everything off. Level scripts only.
function actor.catch_woody() return raw_host("level_catch", "*") == true end

-- Score and level end (Build 84, level scripts only). The score is the level's prank percentage, 0..100.
--   score.get()      current score          score.add(n)   add n (may be negative), returns the new score
--   score.set(n)     set it                 goal.get()     the score that wins the level (100 unless changed)
--   goal.set(n)      win as soon as score >= n (goal.set(0) = the level is won at once); goal.set() = back to 100
--   game.win()       the level is won now (rank follows the score)   game.lose()   time over, the level is lost
score, goal = {}, {}
local function num_arg(v, what) if type(v) ~= "number" then error(what .. ": a number is expected, got " .. type(v), 3) end return v end
function score.get() return raw_host("score_get", "*") end
function score.add(n) num_arg(n, "score.add") if raw_host("score_add", "*", n) ~= true then return nil end return raw_host("score_get", "*") end
function score.set(n) num_arg(n, "score.set") if raw_host("score_set", "*", n) ~= true then return nil end return raw_host("score_get", "*") end
function goal.get() return raw_host("goal_get", "*") end
function goal.set(n) if n ~= nil then num_arg(n, "goal.set") end return raw_host("goal_set", "*", n or -1) == true end
function game.win() return raw_host("level_win", "*") == true end
function game.lose() return raw_host("level_lose", "*") == true end
do
local cu = { enabled = false, hovered = "", registered = false, filter = nil, inside = {} }
local function leave(who)
  local object = cu.inside[who]
  cu.inside[who] = nil
  if object then actor.use(who, object, "leave") end
end
function actor.click_use(enabled, filter)
  if filter ~= nil and type(filter) ~= "function" then error("actor.click_use: filter must be a function", 2) end
  cu.enabled = enabled ~= false
  cu.filter = filter
  if cu.registered then return true end
  cu.registered = true
  on("hover", function(name) cu.hovered = name or "" end)
  on("mouse_down", function(button)
    if not cu.enabled then return end
    local who = actor.controlled()
    if not who or who == "woody" then return end
    local object = cu.hovered
    if button == "right" then leave(who) return end
    if button ~= "left" then return end
    if object == "woody" then actor.catch_woody() return end
    local inside = cu.inside[who]
    if inside and object ~= inside then leave(who) return end
    local names, has = (object ~= "" and action.list(object, who) or {}), {}
    for _, act in ipairs(names) do has[act] = true end
    if not inside and has.enter and has.leave then
      cu.inside[who] = object
      actor.use(who, object, "enter")
      return
    end
    if object == "" then return end
    local options = {}
    for _, act in ipairs(names) do
      if not (inside and (act == "enter" or act == "leave"))
         and (not cu.filter or cu.filter(object, act) ~= false) then options[#options + 1] = act end
    end
    local pick = math.pick(options)
    if pick then actor.use(who, object, pick) end
  end)
  return true
end
end
-- The action as the game holds it now (level code only): actor, actoranim, actornextanim,
-- objanim, objnextanim, behavior, behavioractor (text), time, noise (numbers), always (true/false).
function action.get(object, name, who)
  name_arg(object, "action.get: object name") name_arg(name, "action.get: action name")
  if who ~= nil then name_arg(who, "action.get: actor name") end
  local t = attributes(raw_host("action_get", object, name, who or ""))
  if not t then return nil end
  t.time, t.noise, t.always = tonumber(t.time), tonumber(t.noise), t.always == "1"
  return t
end
-- Change the action during play; applies from the next time an actor starts it.
-- values = { time = 30, noise = 2, always = true, actoranim = "use_low", objanim = "", ... }
local action_fields = { actoranim = true, actornextanim = true, objanim = true, objnextanim = true,
  behavior = true, behavioractor = true, time = "n", noise = "n", always = "b" }
function action.set(object, name, values, who)
  name_arg(object, "action.set: object name") name_arg(name, "action.set: action name")
  if type(values) ~= "table" then error("action.set: values table expected, e.g. { time = 30 }", 2) end
  if who ~= nil then name_arg(who, "action.set: actor name") end
  local ok = true
  for k, v in pairs(values) do
    local kind = action_fields[k]
    if not kind then error("action.set: unknown field " .. tostring(k), 2) end
    if kind == "n" then
      if math.type(v) == nil then error("action.set: " .. k .. " must be a number", 2) end
      v = tostring(math.floor(v))
    elseif kind == "b" then
      v = v and "1" or "0"
    elseif type(v) ~= "string" or #v > 64 or v:find("[%c]") then
      error("action.set: " .. k .. " must be a name (text, \"\" = none)", 2)
    end
    if raw_host("action_set", object, name, (who or "") .. "\n" .. k .. "\n" .. v) ~= true then ok = false end
  end
  return ok
end

-- world sprites -------------------------------------------------------------
-- gfx.define declares a new object, written into the level's objects.xml, gfxdata.xml,
-- anims.xml and level.xml as the game loads them, so the game itself draws it in its
-- layer, animates and hit-tests it. init.lua only. Pictures live where the game keeps
-- them: gfxdata.bnd, <gfx>/<frame> (gfx = name unless given).
--   gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 300, y = 280, layer = 12,
--               frames = { "ghost1.tga", "ghost2.tga" }, type = "loop",
--               animations = { fly = { frames = { "fly1.tga" }, type = "oneshot" } },
--               region = { x = 300, y = 280, w = 64, h = 80 } }
-- With gfx = an existing picture folder and no frames, the object reuses that graphics.
gfx = {}
local function gfx_text(v, what, slash, optional)
  if v == nil and optional then return "" end
  local pattern = slash and "^[%w_%-%./]+$" or "^[%w_%-%.]+$"
  if type(v) ~= "string" or #v > 64 or not v:match(pattern) or v:find("%.%.") then
    error("gfx.define: " .. what .. " must be a name of letters, digits, _ - ." .. (slash and " /" or ""), 3)
  end
  return v
end
local function gfx_frames(list, what)
  if type(list) ~= "table" or #list == 0 then error("gfx.define: " .. what .. " needs a list of frame files", 3) end
  local out = {}
  for i, f in ipairs(list) do
    gfx_text(f, what .. " frame " .. i, false)
    if not (f:lower():match("%.tga$") or f:lower():match("%.bmp$")) then error("gfx.define: frame " .. f .. " must be .tga or .bmp", 3) end
    out[#out + 1] = f
  end
  return table.concat(out, ",")
end
function gfx.define(def)
  if type(def) ~= "table" then error("gfx.define{ level = ..., name = \"lir/ghost\", frames = {...} } expected", 2) end
  if scope ~= "global" then error("gfx.define works only in init.lua: a level reads its XML before its level script runs", 2) end
  local name = gfx_text(def.name, "name", true)
  local folder = gfx_text(def.gfx, "gfx", true, true)
  local function num(v, d, what) v = v == nil and d or v if math.type(v) == nil then error("gfx.define: " .. what .. " must be a number", 3) end return math.floor(v) end
  local kind = def.type or "loop"
  if kind ~= "loop" and kind ~= "oneshot" then error("gfx.define: type must be loop or oneshot", 2) end
  local anims = {}
  if def.frames ~= nil or folder == "" or folder == name then anims[1] = "ms:" .. kind .. ":" .. gfx_frames(def.frames, "frames") end
  if def.animations ~= nil then
    if type(def.animations) ~= "table" then error("gfx.define: animations must be a table", 2) end
    local names = {}
    for k in pairs(def.animations) do names[#names + 1] = k end
    table.sort(names)
    for _, k in ipairs(names) do
      local a = def.animations[k]
      gfx_text(k, "animation name", false)
      if k == "ms" then error("gfx.define: ms is the main animation (frames =)", 2) end
      if type(a) ~= "table" then error("gfx.define: animations." .. k .. " must be { frames = {...}, type = ... }", 2) end
      local t = a.type or "oneshot"
      if t ~= "loop" and t ~= "oneshot" then error("gfx.define: animations." .. k .. ".type must be loop or oneshot", 2) end
      anims[#anims + 1] = k .. ":" .. t .. ":" .. gfx_frames(a.frames, "animations." .. k)
    end
  end
  local r = def.region
  if r ~= nil and type(r) ~= "table" then error("gfx.define: region must be { x =, y =, w =, h = }", 2) end
  return raw_host("gfx_define", gfx_text(def.level, "level", false), name, folder, gfx_text(def.room, "room", true, true), table.concat(anims, ";"),
    num(def.x, 0, "x"), num(def.y, 0, "y"), num(def.layer, 4, "layer"), r and 1 or 0,
    r and num(r.x, 0, "region.x") or 0, r and num(r.y, 0, "region.y") or 0, r and num(r.w, 0, "region.w") or 0, r and num(r.h, 0, "region.h") or 0) == true
end

-- behaviors ---------------------------------------------------------------
-- A behavior is any name the game sends to an actor: from trigger.xml rules or from an
-- action with behavior="..." behavioractor="...". The game only reacts to names it knows;
-- for the others the script decides what happens.
behavior = {}
-- Attributes for a behavior that reached an actor from source: the sending action, then
-- trigger.xml <behavior>, then its <trigger> for that object (later ones win), or nil.
function behavior.info(who, name, source)
  name_arg(who, "behavior.info: actor name") name_arg(name, "behavior.info: behavior name")
  if source ~= nil and type(source) ~= "string" then error("behavior.info: source must be text", 2) end
  return attributes(raw_host("behavior_info", who, name, source or ""))
end
-- fn(actor, source, attributes); return false and the actor does not get it (the game's own reaction is skipped).
function behavior.on(name, fn)
  if type(name) ~= "string" or name == "" then error("behavior.on: behavior name must be text", 2) end
  if type(fn) ~= "function" then error("behavior.on: handler function expected", 2) end
  return on("actor_trigger", function(who, b, source)
    if b == name then return fn(who, source, behavior.info(who, b, source) or {}) end
  end)
end

)LUA" R"LUA(
-- interface clock -------------------------------------------------------
-- Milliseconds of real time, advanced every frame in menus and on the level
-- screen (game ticks only run inside a level). ui.after/every and menu.tween use it.
local ui_now, ui_timers, tweens = 0, {}, {}
ui = {}
function ui.time() return ui_now end
local function ui_timer(ms, fn, repeating, what)
  if math.type(ms) == nil or ms < 0 then error(what .. ": milliseconds must be a number >= 0", 3) end
  if type(fn) ~= "function" then error(what .. ": function expected", 3) end
  order = order + 1
  ui_timers[order] = { at = ui_now + ms, fn = fn, every = repeating and math.max(1, ms) or nil, scope = scope }
  return order
end
function ui.after(ms, fn) return ui_timer(ms, fn, false, "ui.after") end
function ui.every(ms, fn) return ui_timer(ms, fn, true, "ui.every") end
function ui.cancel(id)
  if ui_timers[id] then ui_timers[id] = nil return true end
  if tweens[id] then tweens[id] = nil return true end
  return false
end
-- Easing curves: t goes 0..1, the result is the share of the way done.
local function bounce(t)
  if t < 1 / 2.75 then return 7.5625 * t * t
  elseif t < 2 / 2.75 then t = t - 1.5 / 2.75 return 7.5625 * t * t + 0.75
  elseif t < 2.5 / 2.75 then t = t - 2.25 / 2.75 return 7.5625 * t * t + 0.9375 end
  t = t - 2.625 / 2.75 return 7.5625 * t * t + 0.984375
end
ui.ease = {
  linear = function(t) return t end,
  in_quad = function(t) return t * t end,
  out_quad = function(t) return t * (2 - t) end,
  in_out_quad = function(t) if t < 0.5 then return 2 * t * t end return -1 + (4 - 2 * t) * t end,
  in_cubic = function(t) return t * t * t end,
  out_cubic = function(t) t = t - 1 return t * t * t + 1 end,
  in_out_cubic = function(t) if t < 0.5 then return 4 * t * t * t end t = 2 * t - 2 return 0.5 * t * t * t + 1 end,
  in_back = function(t) local s = 1.70158 return t * t * ((s + 1) * t - s) end,
  out_back = function(t) local s = 1.70158 t = t - 1 return t * t * ((s + 1) * t + s) + 1 end,
  out_bounce = bounce,
  in_bounce = function(t) return 1 - bounce(1 - t) end,
  out_elastic = function(t)
    if t == 0 or t == 1 then return t end
    return 2 ^ (-10 * t) * math.sin((t - 0.075) * (2 * math.pi) / 0.3) + 1
  end,
}
-- Smoothly move an element (element nil = the whole page):
--   menu.tween(page, element, { x =, y = | dx =, dy =, from = { x =, y = }, time = ms, ease = "out_quad"|function, delay = ms,
--                               done = function(page, element) end })
-- A newer tween of the same element replaces the older one. Returns an id for ui.cancel.
function menu.tween(page, element, opts)
  text_arg(page, "menu.tween: page name")
  if element ~= nil then text_arg(element, "menu.tween: element name") end
  if type(opts) ~= "table" then error("menu.tween: options table expected", 2) end
  local time = opts.time or 300
  if math.type(time) == nil or time < 0 then error("menu.tween: time must be milliseconds >= 0", 2) end
  local delay = opts.delay or 0
  if math.type(delay) == nil or delay < 0 then error("menu.tween: delay must be milliseconds >= 0", 2) end
  local ease = opts.ease or "out_quad"
  if type(ease) == "string" then
    if not ui.ease[ease] then error("menu.tween: unknown ease '" .. ease .. "'", 2) end
    ease = ui.ease[ease]
  elseif type(ease) ~= "function" then error("menu.tween: ease must be a name or a function", 2) end
  for _, k in ipairs({ "x", "y", "dx", "dy" }) do
    if opts[k] ~= nil and math.type(opts[k]) == nil then error("menu.tween: " .. k .. " must be a number", 2) end
  end
  if opts.done ~= nil and type(opts.done) ~= "function" then error("menu.tween: done must be a function", 2) end
  if opts.from ~= nil then
    if type(opts.from) ~= "table" or (opts.from.x ~= nil and math.type(opts.from.x) == nil) or (opts.from.y ~= nil and math.type(opts.from.y) == nil) then
      error("menu.tween: from must be { x = number, y = number }", 2)
    end
  end
  local key = page .. "\0" .. (element or "")
  for id, tw in pairs(tweens) do if tw.key == key then tweens[id] = nil end end
  order = order + 1
  tweens[order] = { key = key, page = page, element = element, opts = opts, ease = ease, time = time,
                    start = ui_now + delay, scope = scope, id = order }
  return order
end
function menu.tweening(page, element)
  local key = page .. "\0" .. (element or "")
  for _, tw in pairs(tweens) do if tw.key == key then return true end end
  return false
end
local function place(tw, x, y)
  if tw.element then return raw_host("menu_move", tw.page, tw.element, math.floor(x + 0.5), math.floor(y + 0.5)) == true end
  return raw_host("menu_place", tw.page, math.floor(x + 0.5), math.floor(y + 0.5)) == true
end
local function step_tweens()
  local list = {}
  for id, tw in pairs(tweens) do if tw.start <= ui_now then list[#list + 1] = tw end end
  table.sort(list, function(a, b) return a.id < b.id end)
  for _, tw in ipairs(list) do
    if tweens[tw.id] == tw then
      if not tw.x0 then
        local x, y = raw_host("menu_x", tw.page, tw.element or ""), raw_host("menu_y", tw.page, tw.element or "")
        if math.type(x) == nil then tweens[tw.id] = nil goto continue end     -- page or element is gone
        local o = tw.opts
        local ox, oy = x, y                                  -- where it stands: the default target
        if o.from then x, y = o.from.x or x, o.from.y or y end
        tw.x0, tw.y0 = x, y
        tw.x1 = o.x or (ox + (o.dx or 0))
        tw.y1 = o.y or (oy + (o.dy or 0))
      end
      local t = tw.time > 0 and math.min(1, (ui_now - tw.start) / tw.time) or 1
      local ok, p = pcall(tw.ease, t)
      if not ok or type(p) ~= "number" then p = t end
      if not place(tw, tw.x0 + (tw.x1 - tw.x0) * p, tw.y0 + (tw.y1 - tw.y0) * p) then tweens[tw.id] = nil goto continue end
      if t >= 1 then
        tweens[tw.id] = nil
        if tw.opts.done then scoped(tw.scope, "menu.tween done", tw.opts.done, tw.page, tw.element) end
      end
    end
    ::continue::
  end
end

-- flip, scale and rotation -------------------------------------------------------
--   menu.transform(page, element|nil, { scale = 1.5 | { 1.5, 0.8 }, rotate = 30, flip = "x"|"y"|"xy", pivot = { x, y } })
--   menu.transform(page, element)                       -- back to normal (element nil = the whole page)
--   menu.animate(page, element, { scale = 0.9, rotate = 10, time = 150, ease = "out_quad", delay = 0, from = { scale = 1 }, done = fn })
--   object.transform(name, opts) / object.animate(name, opts)   -- a level object or actor
-- Without a pivot every picture turns about its own centre; { x, y } is a screen point (a page flipped about the middle of the screen).
-- Menu: buttons and animations one by one, or a whole page (all its pictures). Needs Layers99 (the drawing path).
local xf_state, xf_anims = {}, {}
local function xf_new() return { sx = 1, sy = 1, rot = 0, fx = false, fy = false, pivot = false, px = 0, py = 0 } end
local function xf_read(opts, base, who)
  local s = {}
  for k, v in pairs(base) do s[k] = v end
  if opts.scale ~= nil then
    local a, b = opts.scale, opts.scale
    if type(a) == "table" then a, b = a[1], a[2] end
    if math.type(a) == nil or math.type(b) == nil or a <= 0 or b <= 0 or a > 64 or b > 64 then error(who .. ": scale must be a number (or { x, y }) from 0 up to 64", 3) end
    s.sx, s.sy = a, b
  end
  if opts.rotate ~= nil then
    if math.type(opts.rotate) == nil then error(who .. ": rotate must be degrees (clockwise)", 3) end
    s.rot = opts.rotate
  end
  if opts.flip ~= nil then
    if opts.flip ~= false and opts.flip ~= "x" and opts.flip ~= "y" and opts.flip ~= "xy" then error(who .. ": flip must be \"x\", \"y\", \"xy\" or false", 3) end
    s.fx, s.fy = opts.flip == "x" or opts.flip == "xy", opts.flip == "y" or opts.flip == "xy"
  end
  if opts.pivot ~= nil then
    if opts.pivot == false then s.pivot = false
    elseif type(opts.pivot) == "table" and math.type(opts.pivot[1]) and math.type(opts.pivot[2]) then s.pivot, s.px, s.py = true, opts.pivot[1], opts.pivot[2]
    else error(who .. ": pivot must be { x, y } (screen pixels) or false", 3) end
  end
  return s
end
local function xf_put(key, kind, a, b, s)
  local ok
  if kind == "menu" then
    ok = raw_host("menu_transform", a, b or "", s.sx, s.sy, s.rot, s.fx and 1 or 0, s.fy and 1 or 0, s.pivot and 1 or 0, s.px, s.py) == true
  else
    ok = raw_host("effect_transform", a, s.sx, s.sy, s.rot, s.fx and 1 or 0, s.fy and 1 or 0, s.pivot and 1 or 0, s.px, s.py) == true
  end
  xf_state[key] = s
  return ok
end
local function xf_set(kind, a, b, opts, who)
  local key = kind .. "\0" .. a .. "\0" .. (b or "")
  for k2, an in pairs(xf_anims) do if an.key == key then xf_anims[k2] = nil end end
  if opts == nil then return xf_put(key, kind, a, b, xf_new()) end
  if type(opts) ~= "table" then error(who .. ": options table or nil expected", 3) end
  return xf_put(key, kind, a, b, xf_read(opts, xf_state[key] or xf_new(), who))
end
local function xf_animate(kind, a, b, opts, who)
  if type(opts) ~= "table" then error(who .. ": options table expected", 3) end
  local key = kind .. "\0" .. a .. "\0" .. (b or "")
  local time, delay = opts.time or 300, opts.delay or 0
  if math.type(time) == nil or time < 0 or math.type(delay) == nil or delay < 0 then error(who .. ": time and delay are milliseconds >= 0", 3) end
  local ease = opts.ease or "out_quad"
  if type(ease) == "string" then
    if not ui.ease[ease] then error(who .. ": unknown ease '" .. ease .. "'", 3) end
    ease = ui.ease[ease]
  elseif type(ease) ~= "function" then error(who .. ": ease must be a name or a function", 3) end
  if opts.done ~= nil and type(opts.done) ~= "function" then error(who .. ": done must be a function", 3) end
  local base = xf_state[key] or xf_new()
  local from = opts.from and xf_read(opts.from, base, who) or base
  local to = xf_read(opts, base, who)
  for k2, an in pairs(xf_anims) do if an.key == key then xf_anims[k2] = nil end end
  order = order + 1
  xf_anims[order] = { key = key, kind = kind, a = a, b = b, from = from, to = to, ease = ease, time = time,
                      start = ui_now + delay, scope = scope, done = opts.done, id = order, who = who }
  return order
end
local function step_xf()
  local list = {}
  for id, an in pairs(xf_anims) do if an.start <= ui_now then list[#list + 1] = an end end
  table.sort(list, function(x, y) return x.id < y.id end)
  for _, an in ipairs(list) do
    if xf_anims[an.id] == an then
      local t = an.time > 0 and math.min(1, (ui_now - an.start) / an.time) or 1
      local ok, p = pcall(an.ease, t)
      if not ok or type(p) ~= "number" then p = t end
      local s = {}
      for k, v in pairs(an.to) do s[k] = v end
      s.sx = an.from.sx + (an.to.sx - an.from.sx) * p
      s.sy = an.from.sy + (an.to.sy - an.from.sy) * p
      s.rot = an.from.rot + (an.to.rot - an.from.rot) * p
      if t < 1 then s.fx, s.fy = an.from.fx, an.from.fy end
      if s.sx < 0.001 then s.sx = 0.001 end
      if s.sy < 0.001 then s.sy = 0.001 end
      local applied = xf_put(an.key, an.kind, an.a, an.b, s)
      if t >= 1 or (not applied and an.kind == "menu") then
        xf_anims[an.id] = nil
        if t >= 1 and an.done then scoped(an.scope, an.who .. " done", an.done, an.a, an.b) end
      end
    end
  end
end
function menu.transform(page, element, opts)
  text_arg(page, "menu.transform: page name")
  if element ~= nil then text_arg(element, "menu.transform: element name") end
  return xf_set("menu", page, element, opts, "menu.transform")
end
function menu.animate(page, element, opts)
  text_arg(page, "menu.animate: page name")
  if element ~= nil then text_arg(element, "menu.animate: element name") end
  return xf_animate("menu", page, element, opts, "menu.animate")
end
function menu.animating(page, element)
  local key = "menu\0" .. page .. "\0" .. (element or "")
  for _, an in pairs(xf_anims) do if an.key == key then return true end end
  return false
end
function object.transform(name, opts)
  name_arg(name, "object.transform: object name")
  return xf_set("object", name, nil, opts, "object.transform")
end
function object.animate(name, opts)
  name_arg(name, "object.animate: object name")
  return xf_animate("object", name, nil, opts, "object.animate")
end

-- input -------------------------------------------------------------------------
-- Events (on(...)): key_down(key), key_up(key), mouse_move(x, y), mouse_down(button, x, y),
-- mouse_up(button, x, y), wheel(steps, x, y). Keys: "a".."z", "0".."9", "f1".."f12", "space",
-- "enter", "escape", "tab", "backspace", "shift", "ctrl", "alt", "left", "right", "up", "down",
-- "insert", "delete", "home", "end", "pageup", "pagedown". Buttons: "left", "right", "middle".
-- Screen coordinates of the game window. Nothing arrives while the console is open.
-- input.capture({ "w", "a", "s", "d", "mouse_left" }) keeps those from the game (the script
-- still gets the events); input.capture(list, false) gives them back.
input = {}
function input.capture(list, on)
  if type(list) == "string" then list = { list } end
  if type(list) ~= "table" or #list == 0 then error("input.capture: a key name or a list of key names expected", 2) end
  for _, k in ipairs(list) do if type(k) ~= "string" or k:find(",") then error("input.capture: key names are text", 2) end end
  return raw_host("input_capture", table.concat(list, ","), on ~= false) == true
end
function input.release_all() return raw_host("input_release") == true end
function input.held(key)
  if type(key) ~= "string" then error("input.held: key name expected", 2) end
  return raw_host("input_held", key) == true
end
function input.mouse() return raw_host("input_mouse_x"), raw_host("input_mouse_y") end
-- Put the mouse pointer at window coordinates x, y (inside the game window).
function input.warp(x, y)
  if math.type(x) == nil or math.type(y) == nil then error("input.warp: x and y must be numbers", 2) end
  return raw_host("input_warp", math.floor(x), math.floor(y)) == true
end

-- sounds and music ------------------------------------------------------------
-- Sounds are files from sfxdata, named by their path as in sfxdata.xml.
sound, music = {}, {}
local function sound_path(v, what)
  local file = type(v) == "string" and v:lower()
  local ext = file and file:match("^[%w_%-%./]+%.([%w]+)$")
  if (ext ~= "wav" and ext ~= "mp3" and ext ~= "ogg") or file:find("..", 1, true) then
    error(what .. ': a sound file path such as "sfx/applause.wav" expected', 3)
  end
  return file
end
-- While the level is being set up there may be a live World, but no GUI audio
-- wrapper yet. Hold one-shot requests for this level only, never replay them in
-- the next level. In an ordinary menu/tick the call keeps its immediate behavior.
local pending_audio, audio_retry = {}, nil
local function flush_audio()
  if #pending_audio == 0 then
    if audio_retry then ui.cancel(audio_retry) audio_retry = nil end
    return
  end
  if raw_host("sound_ready") == false then return end
  if audio_retry then ui.cancel(audio_retry) audio_retry = nil end
  local batch = pending_audio
  pending_audio = {}
  for _, r in ipairs(batch) do if r.level == level then safe("deferred sound", r.run) end end
end
on("level_screen", flush_audio)
local function defer_audio(fn, tag)
  if not level or #pending_audio >= 64 then return false end
  pending_audio[#pending_audio + 1] = {level = level, run = fn, tag = tag}
  if not audio_retry then audio_retry = ui.every(30, flush_audio) end
  return true
end
local function play_audio(op, file, ...)
  local args = pack(...)
  local function play() return raw_host(op, file, unpack(args, 1, args.n)) == true end
  if level and raw_host("sound_ready") == false then return defer_audio(play, file) end
  return play()
end
function sound.play(file, volume, pan)
  file = sound_path(file, "sound.play")
  volume, pan = volume or 1, pan or 0.5
  if math.type(volume) == nil or math.type(pan) == nil then error("sound.play: volume and pan must be numbers 0..1", 2) end
  return play_audio("sound_play", file, math.max(0, math.min(1, volume)) + 0.0, math.max(0, math.min(1, pan)) + 0.0)
end
function sound.stop(file)
  file = sound_path(file, "sound.stop")
  local removed = false
  for i = #pending_audio, 1, -1 do
    if pending_audio[i].tag == file then table.remove(pending_audio, i) removed = true end
  end
  local stopped = raw_host("sound_stop", file) == true
  return stopped or removed
end
function sound.jingle(file) return play_audio("sound_jingle", sound_path(file, "sound.jingle")) end

local music_revision, music_selection = 0, nil
local function set_world_music(file)
  local this_level, revision = level, music_revision + 1
  local key = file and "script:" .. file or "*"
  local function apply()
    if file and raw_host("sound_music_add", key, file) ~= true then return false end
    return raw_host("world_music", key)
  end
  local function on_tick()
    after(0, function()
      if level == this_level and music_revision == revision and apply() ~= true then
        raw_log("music: deferred world request could not be applied.")
      end
    end)
  end
  if file and raw_host("sound_ready") == false then
    if not defer_audio(on_tick) then return false end
  else
    local result = apply()
    if result == nil then on_tick()           -- requested from the interface, not a live World tick
    elseif result ~= true then return false end
  end
  music_revision, music_selection = revision, file
  return true
end
-- The level's native music dispatcher uses its stock fade (500 ms on Build 84).
-- The optional fade is used only by the direct GUI music call outside a level.
function music.play(file, fade)
  file = sound_path(file, "music.play")
  fade = fade or 500
  if math.type(fade) == nil or fade < 0 or fade > 2147483647 or fade ~= fade then
    error("music.play: fade must be milliseconds >= 0 and fit a native integer", 2)
  end
  if level then return set_world_music(file) end
  local key = "script:" .. file
  if raw_host("sound_music_add", key, file) ~= true then return false end
  return raw_host("sound_music_play", key, math.floor(fade)) == true
end
-- Silence now; a running World still has the authority to post its own music.
function music.stop()
  music_revision = music_revision + 1
  if level and raw_host("sound_ready") == false then
    return defer_audio(function() raw_host("sound_music_stop") end)
  end
  return raw_host("sound_music_stop") == true
end
function music.reset() if not level then return false end return set_world_music(nil) end

do_scene_music = function(s, file, fade)
  local prior = music_selection
  local own = s.music_revision == music_revision
  if not music.play(file, fade) then return false end
  if not own then s.prior_music = prior end
  s.music_revision = music_revision
  return true
end
restore_scene_music = function(s, outcome)
  if outcome ~= "level_end" and level and s.music_revision == music_revision then
    set_world_music(s.prior_music)                 -- only restore the override this scene still owns
  end
end
local function reset_level_audio()
  pending_audio = {}
  if audio_retry then ui.cancel(audio_retry) audio_retry = nil end
  music_revision, music_selection = music_revision + 1, nil
end

-- camera ------------------------------------------------------------------------
-- Positions are level coordinates of the view's top-left corner (the view is 800x512).
--   local x, y = camera.pos()          local vw, vh, lw, lh = camera.size()
--   camera.set(400, 0)                 -- jump and hold there (the player cannot scroll)
--   camera.move_to(800, 0)             -- the game's own slide; the player keeps control
--   camera.move_to(800, 0, 48, "in_out_quad")   -- scripted slide in ticks, then held
--   camera.center("lir/tv" [, true])    -- slide (or jump) so an object is in the middle
--   camera.follow("neighbor")           -- keep an actor or object in the middle
--   camera.shake(6, 400)                -- pixels, milliseconds (only the picture shakes)
--   camera.release()                    -- give the camera back to the game
camera = {}
local cam = { follow = nil, tween = nil }
local function cam_state()
  local s = raw_host("camera_state")
  if type(s) ~= "string" then return nil end
  local ox, oy, w, h = s:match("^(%-?%d+) (%-?%d+) (%-?%d+) (%-?%d+)$")
  return tonumber(ox), tonumber(oy), tonumber(w), tonumber(h)
end
function camera.pos()
  local ox, oy = cam_state()
  if not ox then return nil end
  return -ox, -oy
end
function camera.size()
  local _, _, w, h = cam_state()
  if not w then return nil end
  return 800, 512, w, h
end
local function cam_number(v, what) if math.type(v) == nil then error(what .. " must be a number", 3) end return math.floor(v) end
local function cam_stop() if cam.follow then off(cam.follow) cam.follow = nil end cam.tween = nil cam.used = true end
function camera.set(x, y)
  x, y = cam_number(x, "camera.set: x"), cam_number(y, "camera.set: y")
  cam_stop()
  return raw_host("camera_hold", -x, -y, true) == true
end
function camera.move_to(x, y, time, ease)
  x, y = cam_number(x, "camera.move_to: x"), cam_number(y, "camera.move_to: y")
  cam_stop()
  if time == nil then
    raw_host("camera_hold", 0, 0, false)
    return raw_host("camera_target", -x, -y) == true
  end
  if math.type(time) == nil or time < 0 then error("camera.move_to: time must be ticks >= 0", 2) end
  ease = ease or "in_out_quad"
  if type(ease) == "string" then
    if not ui.ease[ease] then error("camera.move_to: unknown ease '" .. ease .. "'", 2) end
    ease = ui.ease[ease]
  elseif type(ease) ~= "function" then error("camera.move_to: ease must be a name or a function", 2) end
  local x0, y0 = camera.pos()
  if not x0 then return false end
  cam.tween = { x0 = x0, y0 = y0, x1 = x, y1 = y, time = time, ease = ease, first = ticks }
  return true
end
function camera.center(name, instant)
  name_arg(name, "camera.center: object name")
  local s = raw_host("camera_centre", name)
  if type(s) ~= "string" then return false end
  local ox, oy = s:match("^(%-?%d+) (%-?%d+)$")
  if instant then return camera.set(-tonumber(ox), -tonumber(oy)) end
  return camera.move_to(-tonumber(ox), -tonumber(oy))
end
function camera.follow(name)
  name_arg(name, "camera.follow: object name")
  cam_stop()
  local function keep()
    local s = raw_host("camera_centre", name)
    if type(s) ~= "string" then return end
    local ox, oy = s:match("^(%-?%d+) (%-?%d+)$")
    raw_host("camera_hold", tonumber(ox), tonumber(oy), true)
  end
  keep()
  cam.follow = every(1, keep)
  cam.follow_name = name
  return true
end
function camera.following() return cam.follow and cam.follow_name or nil end
-- Where an actor or object is on the screen now (800x512): the game's own graphic position (room
-- offset and position in the room) against the camera. Returns x, y, or nil when it is unknown.
function camera.screen(name)
  name_arg(name, "camera.screen: object name")
  local s = raw_host("camera_centre", name)
  local ox, oy = cam_state()
  if type(s) ~= "string" or not ox then return nil end
  local cx, cy = s:match("^(%-?%d+) (%-?%d+)$")
  if not cx then return nil end
  return 400 + ox - tonumber(cx), 256 + oy - tonumber(cy)
end
-- A text file of the game's data (level_peep/anims.xml ...); a mod archive's copy wins. nil when there is none.
function game.read_data(path)
  if type(path) ~= "string" then error("game.read_data(\"level_peep/anims.xml\") expected", 2) end
  local s = raw_host("gamedata_read", path)
  return type(s) == "string" and s or nil
end
function camera.shake(pixels, ms)
  pixels, ms = cam_number(pixels or 6, "camera.shake: pixels"), cam_number(ms or 300, "camera.shake: milliseconds")
  return raw_host("camera_shake", math.max(0, math.min(64, pixels)), math.max(1, ms)) == true
end
function camera.release()
  cam_stop()
  return raw_host("camera_hold", 0, 0, false) == true
end
local function step_camera()
  local tw = cam.tween
  if not tw then return end
  local t = tw.time > 0 and math.min(1, (ticks - tw.first) / tw.time) or 1
  local ok, p = pcall(tw.ease, t)
  if not ok or type(p) ~= "number" then p = t end
  local x, y = tw.x0 + (tw.x1 - tw.x0) * p, tw.y0 + (tw.y1 - tw.y0) * p
  raw_host("camera_hold", -math.floor(x + 0.5), -math.floor(y + 0.5), true)
  if t >= 1 then cam.tween = nil end                         -- stays held at the end
end

-- objects from other levels -------------------------------------------------------
-- init.lua only (the level reads its XML before its level script runs):
--   object.borrow{ level = "level_sofa", from = "level_peep:lir/tv" }                 -- there, hidden
--   object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "lir/tv2", room = "lir", layer = 3 }
-- Its objects.xml block (actions included), graphics and animations are copied into the
-- level when it loads. With a room it stands there as in its own level; without one it
-- waits, and object.place(name, room) brings it in at any moment ("spawn").
function object.borrow(def)
  if type(def) ~= "table" then error("object.borrow{ level = ..., from = \"level_peep:lir/tv\" } expected", 2) end
  if scope ~= "global" then error("object.borrow works only in init.lua: a level reads its XML before its level script runs", 2) end
  if type(def.from) ~= "string" then error("object.borrow: from must be \"level:object\", for example \"level_peep:lir/tv\"", 2) end
  local from_level, from_name = def.from:match("^([%w_%-]+):([%w_%-%./]+)$")
  if not from_level then error("object.borrow: from must be \"level:object\", for example \"level_peep:lir/tv\"", 2) end
  local name = def.name or from_name
  if type(def.level) ~= "string" or type(name) ~= "string" then error("object.borrow: level and name are texts", 2) end
  if def.room ~= nil and type(def.room) ~= "string" then error("object.borrow: room must be a room name", 2) end
  local layer = def.layer or -1
  if math.type(layer) == nil then error("object.borrow: layer must be a number 0..99", 2) end
  return raw_host("gfx_borrow", def.level, from_level, from_name, name, def.room or "", math.floor(layer)) == true
end
-- passages between rooms ------------------------------------------------------------
-- init.lua only (the level reads its XML before its level script runs):
--   door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft",
--                x = 300, y = 0, back_x = -250, back_y = 0 }
-- The mod writes what the game itself has for every passage: the door pair kit/bal and bal/kit in
-- objects.xml, and in level.xml, inside each room, the <door> (x, y = place in "from", back_x,
-- back_y = place in "to", as the stock doors' position) and the <neighbor> link. gfx is the stock
-- look: doorleft (default) or doorback; "none" writes a door without any picture (the game accepts it; drawing it is untested). layer defaults to 1, costs (path cost) to 1000.
-- Both rooms must exist in the level's level.xml; a missing one is told in the log and skipped.
door = {}
function door.define(def)
  if type(def) ~= "table" then error("door.define{ level = ..., from = ..., to = ... } expected", 2) end
  if scope ~= "global" then error("door.define works only in init.lua: a level reads its XML before its level script runs", 2) end
  if type(def.level) ~= "string" or type(def.from) ~= "string" or type(def.to) ~= "string" then
    error("door.define: level, from and to are texts, for example level_sofa, kit, bal", 2)
  end
  local gfx = def.gfx or "doorleft"
  if type(gfx) ~= "string" then error("door.define: gfx must be doorleft, doorback or none", 2) end
  local num = { layer = 1, x = 0, y = 0, back_x = 0, back_y = 0, costs = 1000 }
  for key, default in pairs(num) do
    local v = def[key]
    if v == nil then v = default end
    if math.type(v) == nil then error("door.define: " .. key .. " must be a number", 2) end
    num[key] = math.floor(v)
  end
  return raw_host("door_define", def.level, def.from, def.to, gfx, num.layer, num.x, num.y, num.back_x, num.back_y, num.costs) == true
end
-- A new actor: a copy of the neighbor (graphics, animations and behaviour) under your own name.
--   actor.define{ level = "level_peep", name = "guard", room = "lir", x = 300, y = 420 }
-- Give it a route in that level's neighbor_path.json ({"actor":"guard","paths":[...]}), the same as
-- for neighbor2. Pictures come from gfxdata.bnd folder "<name>/" when you add one, else the neighbor's.
-- Up to 6 new actors. Works only in init.lua (a level reads its XML before its script runs).
function actor.define(def)
  if type(def) ~= "table" then error("actor.define{ level = ..., name = ..., room = ... } expected", 2) end
  if scope ~= "global" then error("actor.define works only in init.lua: a level reads its XML before its level script runs", 2) end
  if type(def.level) ~= "string" or type(def.name) ~= "string" then error("actor.define: level and name are texts, for example level_peep, guard", 2) end
  local num = { layer = 4, x = 0, y = 0 }
  for key, default in pairs(num) do
    local v = def[key]
    if v == nil then v = default end
    if math.type(v) == nil then error("actor.define: " .. key .. " must be a number", 2) end
    num[key] = math.floor(v)
  end
  return raw_host("gfx_actor", def.level, def.name, def.room or "", num.layer, num.x, num.y) == true
end
-- debug.mode(): hitbox-less debug overlay (actors, objects, vision tracers); see lua/debugmode.lua.
debug = {}
function debug.mode(arg) return require("debugmode").mode(arg) end
-- XML extensions: attributes the game does not know, written in level.xml / objects.xml.
-- xml.attribute (init.lua only) declares one; the loader takes it out before the game reads the file;
-- on("xml_element", fn) or xml.on(tag, fn) then receives { file, tag, name, parent, attrs } at level start.
--   xml.attribute{ tag = "actor", name = "sight" }            -- <actor name="neighbor" sight="cone"/>
--   xml.attribute{ tag = "actor", name = "sight_*" }          -- a prefix: sight_range, sight_angle ...
xml = {}
local xml_declared = false
function xml.attribute(def)
  if type(def) ~= "table" or type(def.name) ~= "string" then error("xml.attribute{ tag = \"actor\", name = \"sight\" } expected", 2) end
  if scope ~= "global" then error("xml.attribute works only in init.lua: a level reads its XML before its level script runs", 2) end
  xml_declared = true
  return raw_host("xml_attribute", def.tag or "*", def.name) == true
end
function xml.on(tag, fn)
  if type(tag) ~= "string" or type(fn) ~= "function" then error("xml.on(tag, function(element)) expected", 2) end
  return on("xml_element", function(_, element) fn(element) end, tag)
end
-- every custom element found in this level's files
function xml.elements(name)
  local out = {}
  local seen = raw_host("xml_seen", name or game.level or "")
  for line in (type(seen) == "string" and seen or ""):gmatch("[^\n]+") do
    local f = {}
    for part in (line .. "\t"):gmatch("(.-)\t") do f[#f + 1] = part end
    if #f >= 5 then
      local attrs = {}
      for key, value in f[5]:gmatch("([^|=]+)=([^|]*)") do attrs[key] = value end
      out[#out + 1] = { file = f[1], tag = f[2], name = f[3], parent = f[4], attrs = attrs }
    end
  end
  return out
end
-- Bring an object into a room now (shown); a borrowed object without a room waits for this.
function object.spawn(name, room, x, y)
  name_arg(name, "object.spawn: object name") name_arg(room, "object.spawn: room name")
  if not object.place(name, room) then return false end
  if x ~= nil then object.move(name, x, y or 0) end
  return true
end

-- object effects (drawn by Layers99 inside the game's own layer pass) -----------
--   object.effect("lir/tv", { alpha = 0.5, tint = { 1, 0.5, 0.5 }, add = { 0.2, 0, 0 }, blend = "screen" })
--   object.effect("lir/tv", nil)                    -- back to normal
-- alpha 0..1; tint multiplies r, g, b (and a) 0..4; add brightens r, g, b 0..1; blend is
-- one of the 27 Layers99 modes. Fields left out keep their value. Alpha 0 also makes
-- the object unclickable. Effects end with the level.
local effects = {}
local blend_names = {}
for _, n in ipairs({ "normal", "dissolve", "darken", "multiply", "color_burn", "linear_burn", "darker_color", "lighten",
  "screen", "color_dodge", "linear_dodge", "lighter_color", "overlay", "soft_light", "hard_light", "vivid_light",
  "linear_light", "pin_light", "hard_mix", "difference", "exclusion", "subtract", "divide", "hue", "saturation",
  "color", "luminosity" }) do blend_names[n] = true end
local function effect_state(name)
  local e = effects[name]
  if e then return { alpha = e.alpha, tint = { e.tint[1], e.tint[2], e.tint[3], e.tint[4] }, add = { e.add[1], e.add[2], e.add[3] }, blend = e.blend } end
  return { alpha = 1, tint = { 1, 1, 1, 1 }, add = { 0, 0, 0 }, blend = "normal" }
end
local function send_effect(name, e)
  effects[name] = e
  return raw_host("effect_set", name, e.alpha + 0.0, e.tint[1] + 0.0, e.tint[2] + 0.0, e.tint[3] + 0.0, e.tint[4] + 0.0,
    e.add[1] + 0.0, e.add[2] + 0.0, e.add[3] + 0.0, e.blend) == true
end
local function color_arg(v, what, n, hi)
  if type(v) ~= "table" or #v < 3 then error(what .. " must be { r, g, b" .. (n == 4 and "[, a]" or "") .. " } numbers 0.." .. hi, 3) end
  local out = {}
  for i = 1, n do
    local c = v[i]
    if c == nil and i == 4 then c = 1 end
    if math.type(c) == nil or c < 0 or c > hi then error(what .. " must be { r, g, b" .. (n == 4 and "[, a]" or "") .. " } numbers 0.." .. hi, 3) end
    out[i] = c
  end
  return out
end
local function effect_fields(opts, e, what)
  if opts.alpha ~= nil then
    if math.type(opts.alpha) == nil or opts.alpha < 0 or opts.alpha > 1 then error(what .. ": alpha must be 0..1", 3) end
    e.alpha = opts.alpha
  end
  if opts.tint ~= nil then e.tint = color_arg(opts.tint, what .. ": tint", 4, 4) end
  if opts.add ~= nil then e.add = color_arg(opts.add, what .. ": add", 3, 1) end
  if opts.blend ~= nil then
    if not blend_names[opts.blend] then error(what .. ": unknown blend mode '" .. tostring(opts.blend) .. "'", 3) end
    e.blend = opts.blend
  end
  return e
end
function object.effect(name, opts)
  name_arg(name, "object.effect: object name")
  if opts == nil then effects[name] = nil return raw_host("effect_clear", name) == true end
  if type(opts) ~= "table" then error("object.effect: options table or nil expected", 2) end
  local e = effect_fields(opts, effect_state(name), "object.effect")
  if raw_host("gfx_exists", name) == false then
    raw_log("object.effect: there is no object named '" .. name .. "' on this level")
    return false
  end
  return send_effect(name, e)
end
-- The effect an object has now (a copy), or nil.
function object.effects(name) name_arg(name, "object.effects: object name") return effects[name] and effect_state(name) or nil end

-- page transparency and screen fades ------------------------------------------------
--   menu.alpha("splash", 0.5)                         -- at once (a page that is still opening gets it when it opens)
--   menu.fade("mainmenu", 0, 500, "out_quad", function(page) end)   -- smoothly, in interface milliseconds
--   screen.fade_out(400, function() end)             -- the whole screen to black (page "_fade", on top)
--   screen.fade_in(400)                              -- and back
-- Pictures fade inside the game's own drawing (Layers99 with WindowAlphaFix); text written
-- by the game on buttons stays solid. Without Layers99 a page is only shown or hidden.
local fades = {}
function menu.alpha(page, a)
  text_arg(page, "menu.alpha: page name")
  if a == nil then return raw_host("menu_alpha_get", page) end
  if math.type(a) == nil then error("menu.alpha: alpha must be a number 0..1", 2) end
  fades[page] = nil
  return raw_host("menu_alpha", page, math.max(0, math.min(1, a)) + 0.0) == true
end
function menu.fade(page, to, ms, ease, done)
  text_arg(page, "menu.fade: page name")
  if math.type(to) == nil or to < 0 or to > 1 then error("menu.fade: alpha must be a number 0..1", 2) end
  ms = ms or 300
  if math.type(ms) == nil or ms < 0 then error("menu.fade: time must be milliseconds >= 0", 2) end
  if type(ease) == "function" and done == nil then done, ease = ease, nil end
  ease = ease or "linear"
  if type(ease) == "string" then
    if not ui.ease[ease] then error("menu.fade: unknown ease '" .. ease .. "'", 2) end
    ease = ui.ease[ease]
  elseif type(ease) ~= "function" then error("menu.fade: ease must be a name or a function", 2) end
  if done ~= nil and type(done) ~= "function" then error("menu.fade: done must be a function", 2) end
  local from = raw_host("menu_alpha_get", page)
  order = order + 1
  fades[page] = { from = math.type(from) and from or nil, to = to, time = ms, start = ui_now, ease = ease, done = done, scope = scope, id = order }
  return true
end
local function step_fades()
  local list = {}
  for page, f in pairs(fades) do list[#list + 1] = { page = page, f = f } end
  table.sort(list, function(a, b) return a.f.id < b.f.id end)
  for _, item in ipairs(list) do
    local page, f = item.page, item.f
    if fades[page] == f then
      if f.from == nil then                                   -- the page was still opening
        local a = raw_host("menu_alpha_get", page)
        if math.type(a) then f.from = a f.start = ui_now end
      end
      if f.from ~= nil then
        local t = f.time > 0 and math.min(1, (ui_now - f.start) / f.time) or 1
        local ok, p = pcall(f.ease, t)
        if not ok or type(p) ~= "number" then p = t end
        raw_host("menu_alpha", page, math.max(0, math.min(1, f.from + (f.to - f.from) * p)) + 0.0)
        if t >= 1 then
          fades[page] = nil
          if f.done then scoped(f.scope, "menu.fade done", f.done, page) end
        end
      elseif ui_now - f.start > 3000 then fades[page] = nil end  -- never opened
    end
  end
end
-- text bubbles -------------------------------------------------------------------
-- The game's text bubbles (what Woody says over his head, from strings.xml by object + key).
--   on("text_shown", function(owner, object, key) ... end)
--     fires when a bubble is about to show: return false to cancel it, an actor's name to show it over
--     that actor instead, nothing to leave it as it is.
--   bubble.show("neighbor", "lir/sofa", "description")   the text strings.xml has for that object and key, over that actor
--   bubble.hide("neighbor")
-- bubble.show needs one bubble to have been shown in the level before (the engine's command visitor is
-- learnt from the game's own commands); it returns false until then.
bubble = {}
local via_of, shown, refresher = {}, {}, nil   -- actor -> holder; holder -> current bubble
local function forget_bubble(owner)
  local old = shown[owner]
  if old and via_of[old.actor] == owner then via_of[old.actor] = nil end
  if old and old.timer then ui.cancel(old.timer) end
  shown[owner] = nil
end
local function clear_bubbles()
  if refresher then cancel(refresher) refresher = nil end
  for owner in pairs(shown) do forget_bubble(owner) end
end
local function refresh_all()
  local any = false
  for owner, current in pairs(shown) do
    if current.actor ~= owner then
      any = true
      local sx, sy = camera.screen(current.actor)
      local wx, wy = camera.screen("woody")
      if math.type(sx) and math.type(wx) then raw_host("bubble_place", owner, sx, sy, wx, wy) end
    end
  end
  if not any and refresher then cancel(refresher) refresher = nil end
end
function bubble.show(actor, object, key)
  if type(actor) ~= "string" or actor == "" or type(object) ~= "string" or object == "" or type(key) ~= "string" or key == "" then
    error("bubble.show(actor, object, key): three names expected", 2)
  end
  if raw_host("bubble_show", actor, object, key) ~= true then return false end
  local previous = via_of[actor]
  if previous and previous ~= actor then forget_bubble(previous) raw_host("bubble_hide", previous) end
  forget_bubble(actor)
  return true
end
function bubble.via(kind) raw_host("bubble_via", kind or -1) end   -- debug: which scene visitor (0/1) sends the bubble commands
function bubble.hide(actor)
  if type(actor) ~= "string" or actor == "" then error("bubble.hide(actor): actor name expected", 2) end
  local owner = via_of[actor] or actor
  forget_bubble(owner)
  return raw_host("bubble_hide", owner) == true
end
-- bubble.say(actor, text [, { time = ms, look = "cloud", via = "neighbor2" }]): look "cloud" = the cloud pictures (gui/ingame/cloud_*.tga).
-- Without a time it remains until replaced or hidden. A timer belongs to the shown bubble, not to its actor or holder.
function bubble.say(actor, text, options)
  if type(actor) ~= "string" or actor == "" then error("bubble.say(actor, text [, options]): actor name expected", 2) end
  text = tostring(text or "")
  if text == "" then return bubble.hide(actor) end
  local look = type(options) == "table" and options.look or nil
  local via = type(options) == "table" and options.via or nil
  local time = type(options) == "table" and options.time or nil
  local owner = via or actor
  if raw_host("bubble_say", owner, text, look) ~= true then return false end
  local previous = via_of[actor]
  if previous and previous ~= owner then forget_bubble(previous) raw_host("bubble_hide", previous) end
  forget_bubble(owner)
  local current = { actor = actor }
  via_of[actor], shown[owner] = owner, current
  if owner ~= actor and not refresher then refresher = every(1, refresh_all) end
  if time then
    current.timer = ui.after(time, function()
      if shown[owner] == current then bubble.hide(actor) end
    end)
  end
  return true
end

-- crop: show only part of a picture --------------------------------------------------
--   menu.crop(page, element, shape)  /  object.crop(name, shape)   (shape nil = whole picture again)
-- Coordinates are in the picture's own pixels, (0,0) = its top-left. Shapes:
--   { x = 0, y = 0, w = 80, h = 40 [, invert = true] }          a rectangle
--   { circle = true [, cx =, cy =, r =, inner = ring hole] [, invert = true] }   a disc (default: centre, half the short side)
--   { reveal = "bottom"|"top"|"left"|"right", amount = 0..1 }    a level rising from that side (a liquid filling)
--   { sweep = 0..1 [, from = degrees, 0 = up] [, ccw = true] }    a clock hand wiping round the centre
-- menu.crop works on an <animation> or <button> of a page; object.crop on a scene object (it keeps
-- the object's other effects). Needs Layers99 with WindowAlphaFix.
local reveal_sides = { bottom = 0, top = 1, left = 2, right = 3 }
local function crop_args(shape, what)
  if shape == nil then return 0, 0.0, 0.0, 0.0, 0.0, false end
  if type(shape) ~= "table" then error(what .. ": shape table or nil expected", 3) end
  local function num(v, d, name)
    if v == nil then return d end
    if math.type(v) == nil then error(what .. ": " .. name .. " must be a number", 3) end
    return v + 0.0
  end
  local inv = shape.invert == true
  if shape.reveal ~= nil then
    local side = reveal_sides[shape.reveal]
    if not side then error(what .. ": reveal must be bottom, top, left or right", 3) end
    return 3, side + 0.0, math.max(0, math.min(1, num(shape.amount, 1, "amount"))), 0.0, 0.0, false
  elseif shape.sweep ~= nil then
    return 4, math.max(0, math.min(1, num(shape.sweep, 1, "sweep"))), num(shape.from, 0, "from"), shape.ccw and 0.0 or 1.0, 0.0, false
  elseif shape.circle then
    return 2, num(shape.cx, -1e9, "cx"), num(shape.cy, -1e9, "cy"), num(shape.r, 0, "r"), num(shape.inner, 0, "inner"), inv
  end
  return 1, num(shape.x, 0, "x"), num(shape.y, 0, "y"), num(shape.w, 0, "w"), num(shape.h, 0, "h"), inv
end
function menu.crop(page, element, shape)
  text_arg(page, "menu.crop: page name") text_arg(element, "menu.crop: element name")
  local kind, a, b, c, d, inv = crop_args(shape, "menu.crop")
  return raw_host("menu_crop", page, element, kind + 0.0, a, b, c, d, inv) == true
end
function object.crop(name, shape)
  name_arg(name, "object.crop: object name")
  local kind, a, b, c, d, inv = crop_args(shape, "object.crop")
  return raw_host("effect_crop", name, kind + 0.0, a, b, c, d, inv) == true
end

-- A button drawn brighter (its pictures, through Layers99): 0 = normal .. 1 = white.
--   menu.glow("mainmenu", "start", 0.3 [, ms])
local glows = {}
function menu.glow(page, button, amount, ms)
  text_arg(page, "menu.glow: page name") text_arg(button, "menu.glow: button name")
  if math.type(amount) == nil or amount < 0 or amount > 1 then error("menu.glow: amount must be a number 0..1", 2) end
  local key = page .. "\0" .. button
  local g = glows[key] or { page = page, button = button, now = 0 }
  glows[key] = g
  if ms == nil or ms <= 0 then
    g.now, g.target, g.from = amount, nil, nil
    return raw_host("menu_glow", page, button, amount + 0.0) == true
  end
  if math.type(ms) == nil then error("menu.glow: time must be milliseconds", 2) end
  g.from, g.target, g.start, g.time = g.now, amount, ui_now, ms
  return true
end
local function step_glows()
  for key, g in pairs(glows) do
    if g.target then
      local t = math.min(1, (ui_now - g.start) / g.time)
      g.now = g.from + (g.target - g.from) * ui.ease.out_quad(t)
      if raw_host("menu_glow", g.page, g.button, g.now + 0.0) ~= true then glows[key] = nil
      elseif t >= 1 then g.target = nil end
    end
  end
end
-- Hover behaviour for buttons: brighter and a few pixels to the side while the cursor is on them.
--   menu.hover("mainmenu", { "start", "credits", "options", "quit" }, { dx = 5, glow = 0.25, time = 120 })
-- Call it once the buttons stand where they belong (after a fly-in): that place is where they return.
local hovers = {}
function menu.hover(page, buttons, opts)
  text_arg(page, "menu.hover: page name")
  if type(buttons) == "string" then buttons = { buttons } end
  if type(buttons) ~= "table" then error("menu.hover: a button name or a list of names expected", 2) end
  opts = opts or {}
  local dx, dy, glow, time = opts.dx or 5, opts.dy or 0, opts.glow or 0.25, opts.time or 120
  for _, v in ipairs({ dx, dy, glow, time }) do if math.type(v) == nil then error("menu.hover: dx, dy, glow and time must be numbers", 2) end end
  local all = true
  for _, b in ipairs(buttons) do
    text_arg(b, "menu.hover: button name")
    local x, y = menu.pos(page, b)
    if math.type(x) then
      local key = page .. "\0" .. b
      local first = hovers[key] == nil
      hovers[key] = { x = x, y = y, dx = dx, dy = dy, glow = glow, time = time }     -- a later call only updates
      if first then
        menu.on(page, b, function()
          local h = hovers[key]
          menu.tween(page, b, { x = h.x + h.dx, y = h.y + h.dy, time = h.time, ease = "out_quad" })
          if h.glow > 0 then menu.glow(page, b, h.glow, h.time) end
        end, "enter")
        menu.on(page, b, function()
          local h = hovers[key]
          menu.tween(page, b, { x = h.x, y = h.y, time = h.time, ease = "out_quad" })
          if h.glow > 0 then menu.glow(page, b, 0, h.time) end
        end, "leave")
      end
    else all = false end
  end
  return all
end
screen = {}
-- The black page lives in dialogs/screen_fade.xml (a black picture over the whole screen).
function screen.fade_out(ms, done)
  ms = ms or 400
  if not menu.is_open("_fade") then
    menu.alpha("_fade", 0)
    if not menu.open("_fade", "dialogs/screen_fade.xml") then return false end
  end
  return menu.fade("_fade", 1, ms, "linear", done)
end
function screen.fade_in(ms, done)
  ms = ms or 400
  if not menu.is_open("_fade") then
    menu.alpha("_fade", 1)
    if not menu.open("_fade", "dialogs/screen_fade.xml") then return false end
  end
  return menu.fade("_fade", 0, ms, "linear", function(page)
    menu.close("_fade")
    if done then done() end
  end)
end

-- Smoothly move an object on the level (its shift: picture, anims areas and approach points move together):
--   object.tween(name, { x =, y = | dx =, dy =, from = { x =, y = }, time = ticks, ease = "out_quad"|function,
--                        delay = ticks, done = function(name) end })
-- Time is in game ticks like wait() and after(), so it stops while the game is paused.
-- A newer tween of the same object replaces the older one and stops object.follow.
function object.tween(name, opts)
  name_arg(name, "object.tween: object name")
  if type(opts) ~= "table" then error("object.tween: options table expected", 2) end
  local time = opts.time or 24
  if math.type(time) == nil or time < 0 then error("object.tween: time must be ticks >= 0", 2) end
  local delay = opts.delay or 0
  if math.type(delay) == nil or delay < 0 then error("object.tween: delay must be ticks >= 0", 2) end
  local ease = opts.ease or "out_quad"
  if type(ease) == "string" then
    if not ui.ease[ease] then error("object.tween: unknown ease '" .. ease .. "'", 2) end
    ease = ui.ease[ease]
  elseif type(ease) ~= "function" then error("object.tween: ease must be a name or a function", 2) end
  for _, k in ipairs({ "x", "y", "dx", "dy" }) do
    if opts[k] ~= nil and math.type(opts[k]) == nil then error("object.tween: " .. k .. " must be a number", 2) end
  end
  if opts.done ~= nil and type(opts.done) ~= "function" then error("object.tween: done must be a function", 2) end
  if opts.from ~= nil and (type(opts.from) ~= "table" or (opts.from.x ~= nil and math.type(opts.from.x) == nil)
      or (opts.from.y ~= nil and math.type(opts.from.y) == nil)) then
    error("object.tween: from must be { x = number, y = number }", 2)
  end
  local moves = opts.x ~= nil or opts.y ~= nil or opts.dx ~= nil or opts.dy ~= nil or opts.from ~= nil
  local fx
  if opts.alpha ~= nil or opts.tint ~= nil or opts.add ~= nil then
    fx = effect_fields(opts, effect_state(name), "object.tween")   -- the target effect; checked now
  end
  if moves and following[name] then off(following[name].id) following[name] = nil end
  order = order + 1
  object_tweens[name] = { name = name, opts = opts, ease = ease, time = time, start = ticks + delay, scope = scope, id = order,
                          moves = moves or not fx, fx1 = fx }
  return true
end
function object.tweening(name) return object_tweens[name] ~= nil end

-- Play one of the object's (or actor's) animations from anims.xml, from its first frame:
--   object.anim("lir/tv", "on")
--   object.anim("lir/tv", "explode", { next = "ms", done = function(name, animation) end })
-- A oneshot stays on its last frame; then anim_end(name, animation) fires, done runs and
-- `next` starts. A looping animation never ends. The name is checked first: an unknown
-- one returns false (the game would make the object invisible). The object's own
-- actions (a running use) may switch it to another animation; then nothing is reported.
local anim_watch = {}
-- what: "object.anim" / "actor.play"; command: object_anim / actor_play (an actor between rooms is refused).
local function play_anim(what, command, name, animation, opts)
  if opts ~= nil and type(opts) ~= "table" then error(what .. ": options must be { next = ..., done = function }", 3) end
  opts = opts or {}
  if opts.next ~= nil and (type(opts.next) ~= "string" or opts.next == "") then error(what .. ": next must be an animation name", 3) end
  if opts.done ~= nil and type(opts.done) ~= "function" then error(what .. ": done must be a function", 3) end
  -- false = the graphic is there and has no such animation; nil = no graphic to ask
  -- (then GFX ignores the request as well, so it cannot blank anything).
  for _, a in ipairs({ animation, opts.next }) do
    if raw_host("gfx_anim_has", name, a) == false then raw_log(what .. ": " .. name .. " has no animation '" .. a .. "'") return false end
  end
  if raw_host(command, name, animation) ~= true then return false end
  order = order + 1
  anim_watch[name] = { anim = animation, next = opts.next, done = opts.done, scope = scope, since = ticks, id = order, command = command }
  return true
end
function object.anim(name, animation, opts)
  name_arg(name, "object.anim: object name") name_arg(animation, "object.anim: animation name")
  return play_anim("object.anim", "object_anim", name, animation, opts)
end
function actor.play(name, animation, opts)
  name_arg(name, "actor.play: actor name") name_arg(animation, "actor.play: animation name")
  return play_anim("actor.play", "actor_play", name, animation, opts)
end
local function anim_state(name)
  local s = raw_host("gfx_anim_state", name)
  if type(s) ~= "string" then return nil end
  local anim, index, count, loop = s:match("^(.*) (%-?%d+) (%d+) ([01])$")
  if not anim then return nil end
  return anim, tonumber(index), tonumber(count), loop == "1"
end
-- The animation an object shows now, its frame (0 = first) and frame count, and whether it loops.
function object.animation(name)
  name_arg(name, "object.animation: object name")
  local anim, index, count, loop = anim_state(name)
  if not anim then return nil end
  return anim, math.max(0, index), count, loop
end
local function step_anim_watch()
  local list = {}
  for _, w in pairs(anim_watch) do list[#list + 1] = w end
  table.sort(list, function(a, b) return a.id < b.id end)
  for _, w in ipairs(list) do
    local name
    for n, x in pairs(anim_watch) do if x == w then name = n break end end
    if name then
      local anim, index, count, loop = anim_state(name)
      if not anim then anim_watch[name] = nil                 -- the object is gone
      elseif anim ~= w.anim then
        -- The message is played on the next scene update; after that a different
        -- animation means something else took the object over.
        if w.seen or ticks - w.since > 8 then anim_watch[name] = nil end
      else
        if index < count - 1 then w.seen = true end
        if loop then anim_watch[name] = nil                    -- loops never end
        elseif count > 0 and index == count - 1 and
            (w.seen or (count == 1 and ticks > w.since)) then
          anim_watch[name] = nil
          dispatch("anim_end", name, w.anim)
          if w.done then scoped(w.scope, "object.anim done", w.done, name, w.anim) end
          if w.next and anim_watch[name] == nil then
            if raw_host(w.command, name, w.next) == true then
              order = order + 1
              anim_watch[name] = { anim = w.next, scope = w.scope, since = ticks, id = order, command = w.command }
            end
          end
        elseif ticks - w.since > 2000 then anim_watch[name] = nil end
      end
    end
  end
end
function object.untween(name)
  if not object_tweens[name] then return false end
  object_tweens[name] = nil
  return true
end
local function step_object_tweens()
  local list = {}
  for _, tw in pairs(object_tweens) do if tw.start <= ticks then list[#list + 1] = tw end end
  table.sort(list, function(a, b) return a.id < b.id end)
  for _, tw in ipairs(list) do
    if object_tweens[tw.name] == tw then
      if not tw.first then
        if tw.moves then
          local x, y = raw_host("object_x", tw.name), raw_host("object_y", tw.name)
          if math.type(x) == nil then object_tweens[tw.name] = nil goto continue end   -- the object is gone
          local o = tw.opts
          local ox, oy = x, y
          if o.from then x, y = o.from.x or x, o.from.y or y end
          tw.x0, tw.y0 = x, y
          tw.x1 = o.x or (ox + (o.dx or 0))
          tw.y1 = o.y or (oy + (o.dy or 0))
        end
        if tw.fx1 then tw.fx0 = effect_state(tw.name) end
        tw.first = ticks
      end
      local t = tw.time > 0 and math.min(1, (ticks - tw.first) / tw.time) or 1
      local ok, p = pcall(tw.ease, t)
      if not ok or type(p) ~= "number" then p = t end
      if tw.moves then
        local x, y = tw.x0 + (tw.x1 - tw.x0) * p, tw.y0 + (tw.y1 - tw.y0) * p
        if raw_host("object_move", tw.name, math.floor(x + 0.5), math.floor(y + 0.5)) ~= true then object_tweens[tw.name] = nil goto continue end
      end
      if tw.fx1 then
        local a, b = tw.fx0, tw.fx1
        local function mix(u, v) return u + (v - u) * p end
        local e = { alpha = math.max(0, math.min(1, mix(a.alpha, b.alpha))), tint = {}, add = {}, blend = t >= 1 and b.blend or a.blend }
        for i = 1, 4 do e.tint[i] = math.max(0, mix(a.tint[i], b.tint[i])) end
        for i = 1, 3 do e.add[i] = math.max(0, math.min(1, mix(a.add[i], b.add[i]))) end
        send_effect(tw.name, e)
      end
      if t >= 1 then
        object_tweens[tw.name] = nil
        if tw.opts.done then scoped(tw.scope, "object.tween done", tw.opts.done, tw.name) end
      end
    end
    ::continue::
  end
end

)LUA" R"LUA(
-- console help: an example call for each script function -----------------
-- Diagnostics: why does a neighbor not react to Woody? Run diag.neighbor() in the console on a level,
-- play, and send the log. It writes a line every second (rooms, points, animations, jobs of Woody and
-- both neighbors) and a line for every trigger, action, job, block and room change of the neighbors.
diag = diag or {}
local diag_state = { on = false, ids = {}, token = nil }
local function diag_line(...)
  local t = pack(...)
  for i = 1, t.n do t[i] = tostring(t[i]) end
  log("[diag] " .. table.concat(t, " "))
end
local function diag_snap(name)
  local x, y = actor.pos(name)
  return name .. " room=" .. tostring(actor.room(name)) .. " at=" .. tostring(x) .. "/" .. tostring(y)
    .. " anim=" .. tostring(actor.anim(name)) .. " busy=" .. tostring(actor.busy(name)) .. " using=" .. tostring(actor.using(name))
end
function diag.neighbor(enable)
  if enable == nil then enable = not diag_state.on end
  enable = enable and true or false
  if enable == diag_state.on then return diag_state.on end
  diag_state.on = enable
  for _, id in ipairs(diag_state.ids) do off(id) end
  diag_state.ids = {}
  if not enable then diag_state.token = nil diag_line("off") return false end
  local ids, token = diag_state.ids, {}
  diag_state.token = token
  ids[#ids + 1] = on("actor_trigger", function(who, behavior, source) diag_line("trigger", who, behavior, "from", source) end)
  ids[#ids + 1] = on("actor_action", function(who, target, action) diag_line("action", who, target, action) end)
  ids[#ids + 1] = on("actor_job", function(who, code) if who ~= "woody" then diag_line("job", who, code) end end)
  ids[#ids + 1] = on("actor_blocked", function(who, code) diag_line("BLOCKED", who, code) end)
  ids[#ids + 1] = on("actor_room", function(who, room) diag_line("room", who, room) end)
  every(24, function()
    if diag_state.token ~= token then return end
    diag_line(diag_snap("woody"), "|", diag_snap("neighbor"), "|", diag_snap("neighbor2"))
  end)
  diag_line("on: every second a status line; triggers, actions, jobs, blocks and room changes as they happen")
  return true
end

local usage = {
  ["diag.neighbor"] = 'diag.neighbor()   -- on a level: log what the neighbors do; again to stop',
  ["actor.room"] = 'actor.room("neighbor")', ["actor.pos"] = 'actor.pos("woody")',
  ["actor.anim"] = 'actor.anim("woody")', ["actor.using"] = 'actor.using("neighbor")',
  ["actor.busy"] = 'actor.busy("neighbor")', ["actor.list"] = 'actor.list()',
  ["actor.puppet"] = 'actor.puppet("neighbor" [, false = give back])', ["actor.is_puppet"] = 'actor.is_puppet("neighbor")',
  ["actor.control"] = 'actor.control("neighbor" [, false = keep the view]) -- "woody" gives control back', ["actor.controlled"] = 'actor.controlled()',
  ["action.list"] = 'action.list("lir/sofa" [, "neighbor"])', ["actor.catch_woody"] = 'actor.catch_woody()', ["score.get"] = 'score.get()', ["score.add"] = 'score.add(10)', ["score.set"] = 'score.set(50)', ["goal.get"] = 'goal.get()', ["goal.set"] = 'goal.set(50)  -- goal.set() = back to 100', ["game.win"] = 'game.win()', ["game.lose"] = 'game.lose()', ["actor.click_use"] = 'actor.click_use(true [, function(object, action) return true end])',
  ["actor.item"] = 'actor.item("neighbor", "key")', ["actor.give"] = 'actor.give("neighbor", "key" [, 1 = count, negative takes])',
  ["actor.path"] = 'actor.path("woody", { { go = "lir/sofa" }, { wait = 48 }, { use = "lir/tv", action = "use" } } [, { loop = true }])',
  ["actor.path_stop"] = 'actor.path_stop("woody")', ["actor.paths"] = 'actor.paths()',
  ["actor.exists"] = 'actor.exists("neighbor")', ["actor.info"] = 'actor.info("neighbor")',
  ["actor.walk"] = 'actor.walk("woody", "kit", 400, 420 [, true = run])',
  ["actor.go"] = 'actor.go("neighbor", "lir/sofa" [, true = run])', ["actor.through"] = 'actor.through("neighbor", "lir/kit" [, { run = true }])',
  ["actor.use"] = 'actor.use("neighbor", "kit/window", "smoke" [, true = run])',
  ["actor.act"] = 'actor.act("neighbor", "shout0")', ["actor.leave"] = 'actor.leave("neighbor")',
  ["actor.stop"] = 'actor.stop("neighbor")', ["actor.play"] = 'actor.play("woody", "fear1")',
  ["actor.trigger"] = 'actor.trigger("neighbor", "anger" [, "kit"])',
  ["actor.lock"] = 'actor.lock("woody")', ["actor.unlock"] = 'actor.unlock("woody")',
  ["object.exists"] = 'object.exists("lir/tv")', ["object.flags"] = 'object.flags("lir/tv")',
  ["object.room"] = 'object.room("lir/tv")', ["object.pos"] = 'object.pos("lir/tv")',
  ["object.move"] = 'object.move("lir/tv", 300, 420)', ["object.place"] = 'object.place("lir/tv", "kit" [, false = hidden])',
  ["object.remove"] = 'object.remove("lir/tv")', ["object.replace"] = 'object.replace("lir/sofa", "lir/sofa_fartbag")',
  ["object.state"] = 'object.state("kit/fridge", "open")',
  ["object.follow"] = 'object.follow("lir/tv", "woody" [, dx, dy, keep])', ["object.hotspot"] = 'object.hotspot("lir/tv", "woody")', ["object.unfollow"] = 'object.unfollow("lir/tv")',
  ["object.tween"] = 'object.tween("lir/tv", { dx = 100, time = 24, ease = "out_back" })', ["object.untween"] = 'object.untween("lir/tv")',
  ["object.tweening"] = 'object.tweening("lir/tv")',
  ["object.anim"] = 'object.anim("lir/tv", "on", { next = "ms" })', ["object.animation"] = 'object.animation("lir/tv")',
  ["object.game_flag"] = 'object.game_flag("lir/sofa", "hideout", true)', ["object.set_hotspot"] = 'object.set_hotspot("lir/tv", "woody", 500, 420)',
  ["actor.speed"] = 'actor.speed("woody", "mg0")', ["actor.set_speed"] = 'actor.set_speed("woody", "mg0", 12)',
  ["actor.style"] = 'actor.style("neighbor", "run")',
  ["sound.play"] = 'sound.play("sfx/applause.wav", 1, 0.5)', ["sound.stop"] = 'sound.stop("sfx/applause.wav")',
  ["sound.jingle"] = 'sound.jingle("music/jingle_joke.mp3")', ["music.play"] = 'music.play("music/ingame1_fast.mp3", 500)',
  ["music.stop"] = 'music.stop()', ["music.reset"] = 'music.reset()',
  ["input.capture"] = 'input.capture({ "w", "a", "s", "d" })', ["input.held"] = 'input.held("shift")', ["input.mouse"] = 'input.mouse()', ["input.warp"] = 'input.warp(400, 300)',
  ["input.release_all"] = 'input.release_all()',
  ["camera.screen"] = 'camera.screen("woody")  -- x, y on the screen', ["camera.pos"] = 'camera.pos()', ["camera.size"] = 'camera.size()', ["camera.set"] = 'camera.set(400, 0)',
  ["camera.move_to"] = 'camera.move_to(800, 0, 48, "in_out_quad")', ["camera.center"] = 'camera.center("lir/tv")',
  ["camera.follow"] = 'camera.follow("neighbor")', ["camera.shake"] = 'camera.shake(6, 400)', ["camera.release"] = 'camera.release()',
  ["camera.following"] = 'camera.following()',
  ["menu.alpha"] = 'menu.alpha("splash", 0.5)', ["menu.fade"] = 'menu.fade("mainmenu", 0, 500, "out_quad")',
  ["menu.glow"] = 'menu.glow("mainmenu", "start", 0.3, 120)',
  ["bubble.show"] = 'bubble.show("neighbor", "lir/sofa", "description")', ["bubble.hide"] = 'bubble.hide("neighbor")', ["bubble.say"] = 'bubble.say("neighbor", "Any text", { time = 2000 })',
  ["menu.crop"] = 'menu.crop("crowbar", "green", { reveal = "bottom", amount = 0.4 })', ["object.crop"] = 'object.crop("lir/tv", { circle = true, r = 40 })',
  ["menu.text"] = 'menu.text("hud", "score", "42")  /  menu.text("hud", "score")', ["menu.color"] = 'menu.color("hud", "score", 255, 200, 0)',
  ["menu.font"] = 'menu.font("hud", "score", "menu_big")', ["menu.align"] = 'menu.align("hud", "score", "center", "top" [, multiline])',
  ["menu.add_text"] = 'menu.add_text("hud", "noise", { x = 10, y = 10, w = 200, h = 20, font = "menu_normal", text = "hi", color = { 255, 255, 0 } })',
  ["font.list"] = 'font.list()', ["font.exists"] = 'font.exists("menu_big")', ["font.define"] = 'font.define("huge", "Arial", 40, true)',
  ["door.define"] = 'door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft", x = 300, y = 0, back_x = -250, back_y = 0 }  -- init.lua only',
  ["object.borrow"] = 'object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit" }  -- init.lua only',
  ["object.spawn"] = 'object.spawn("kit/tv2", "kit", 300, 420)', ["object.list"] = 'object.list([level])',
  ["script.run"] = 'script.run("mymod/helper", ...)', ["script.exists"] = 'script.exists("mymod/helper")', ["script.unload"] = 'script.unload("mymod/helper")',
  ["math.clamp"] = 'math.clamp(x, 0, 10)', ["math.lerp"] = 'math.lerp(a, b, 0.5)', ["math.round"] = 'math.round(2.5)', ["math.dist"] = 'math.dist(x1, y1, x2, y2)',
  ["math.chance"] = 'math.chance(0.25)', ["math.pick"] = 'math.pick({ "a", "b" })', ["string.split"] = 'string.split("a,b", ",")', ["table.dump"] = 'table.dump(t)',
  ["menu.hover"] = 'menu.hover("mainmenu", { "start", "quit" }, { dx = 5, glow = 0.25, time = 120 })',
  ["screen.fade_out"] = 'screen.fade_out(400, function() end)', ["screen.fade_in"] = 'screen.fade_in(400)',
  ["object.effect"] = 'object.effect("lir/tv", { alpha = 0.5, tint = { 1, 0.6, 0.6 }, blend = "screen" })', ["object.effects"] = 'object.effects("lir/tv")',
  ["object.has_flag"] = 'object.has_flag("lir/tv", "spooky")',
  ["object.set_flag"] = 'object.set_flag("lir/tv", "spooky" [, false])',
  ["menu.open"] = 'menu.open("mods", "dialogs/mods.xml")', ["menu.close"] = 'menu.close("mods")',
  ["menu.is_open"] = 'menu.is_open("mods")', ["menu.show"] = 'menu.show("mods", "yes", false)',
  ["menu.hide"] = 'menu.hide("mods", "yes")', ["menu.move"] = 'menu.move("mods", "yes", 10, 20)',
  ["menu.pos"] = 'menu.pos("mods" [, "yes"])', ["menu.place"] = 'menu.place("mods", 20, 20)',
  ["menu.tween"] = 'menu.tween("mods", "no", { dy = -500, time = 450, ease = "in_back" })',
  ["menu.tweening"] = 'menu.tweening("mods" [, "no"])',
  ["menu.anim"] = 'menu.anim("mods", "lamp", { type = "oneshot", frame = 1, play = true })',
  ["menu.play"] = 'menu.play("mods", "lamp")', ["menu.stop"] = 'menu.stop("mods", "lamp")',
  ["menu.value"] = 'menu.value("options", "musicvolume" [, 50])', ["menu.range"] = 'menu.range("options", "musicvolume" [, 0, 100, 10])',
  ["menu.edit"] = 'menu.edit("console", "line1" [, "text"])', ["menu.level"] = 'menu.level("levels", "lvl3" [, "finished"])', ["menu.frame"] = 'menu.frame("mods", "lamp")', ["menu.draw"] = 'menu.draw("mods", "no", 320, 18)',
  ["menu.vector"] = 'menu.vector("mods", "logo", "star", { x = 40, y = 40, w = 80 })', ["object.vector"] = 'object.vector("woody", "heart", { y = -90, w = 30 })',
  ["menu.splash_continue"] = 'menu.splash_continue()',
  ["menu.on"] = 'menu.on("mods", "yes", function(button) end [, "click"])',
  ["game.start_level"] = 'game.start_level("level_peep")', ["game.options"] = 'game.options()',
  ["game.quit"] = 'game.quit()', ["game.ticks"] = 'game.ticks()', ["game.logicfps"] = 'game.logicfps(24)  -- game.logicfps() = the current rate',
  ["ui.after"] = 'ui.after(500, function() end)', ["ui.every"] = 'ui.every(1000, function() end)',
  ["ui.cancel"] = 'ui.cancel(id)', ["ui.time"] = 'ui.time()',
  ["cursor.define"] = 'cursor.define("ghost", "cursor/ghost.tga", 16, 16)',
  ["action.define"] = 'action.define{ object = "lir/sofa", name = "use", anim = "use_mid", click = true }  (init.lua only)',
  ["action.on"] = 'action.on("lir/sofa", "use", function(who, object, action, attr) end [, "done"])',
  ["action.get"] = 'action.get("lir/tv", "use" [, "woody"])',
  ["action.set"] = 'action.set("lir/tv", "use", { time = 30, actoranim = "use_low" } [, "woody"])',
  ["action.info"] = 'action.info("lir/tv", "use" [, "woody"])',
  ["gfx.define"] = 'gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 300, y = 280, layer = 12, frames = { "ghost1.tga" } }  (init.lua only)',
  ["behavior.on"] = 'behavior.on("smoke_scare", function(who, source, attr) end)',
  ["behavior.info"] = 'behavior.info("woody", "smoke_scare" [, "kit/window"])',
  ["console.echo"] = 'console.echo(false)', ["console.clear"] = 'console.clear()',
  ["console.width"] = 'console.width(80)',
  ["cutscene.play"] = 'cutscene.play("intro1" [, { on_done = function(played) end }])', ["cutscene.fire"] = 'cutscene.fire("menu.start")',
  ["cutscene.reset"] = 'cutscene.reset("intro1")', ["cutscene.seen"] = 'cutscene.seen("intro1")', ["cutscene.list"] = 'cutscene.list()',
  ["store.get"] = 'store.get("key", 0)', ["store.set"] = 'store.set("key", 1)', ["store.save"] = 'store.save()',
  on = 'on("level_start", function(level) end)', off = 'off(id)', emit = 'emit("my_event", 1)',
  after = 'after(48, function() end)', every = 'every(24, function() end)', cancel = 'cancel(id)',
  run = 'run(function() wait(24) log("later") end)', wait = 'wait(24)  (inside run)',
  wait_event = 'wait_event("actor_done" [, "neighbor"])  (inside run)', log = 'log("text", 1)',
}
local usage_of = setmetatable({}, { __mode = "k" })
local function index_usage()
  for name in pairs(usage) do
    local t, f = name:match("^([%w_]+)%.([%w_]+)$")
    local fn = t and type(_G[t]) == "table" and _G[t][f] or (not t and _G[name])
    if type(fn) == "function" then usage_of[fn] = name end
  end
end
local function usage_hint(text)
  for name in tostring(text):gmatch("([%a_][%w_]*%.[%a_][%w_]*)") do
    if usage[name] then return usage[name] end
  end
  local first = tostring(text):match("^[^:]*:%d+: ([%a_][%w_]*)[%(:]") or tostring(text):match("^([%a_][%w_]*)[%(:]")
  return first and usage[first]
end

-- host entry points ----------------------------------------------------
local function clear_level()
  if scene_run then scene_finish(scene_run, "level_end") end
  reset_level_audio()
  for k in pairs(state) do state[k] = nil end
  for _, list in pairs(handlers) do
    for i = #list, 1, -1 do
      if list[i].scope == "level" then list[i].dead = true table.remove(list, i) end
    end
  end
  for id, t in pairs(timers) do if t.scope == "level" then timers[id] = nil end end
  for co, st in pairs(threads) do if st.scope == "level" then threads[co] = nil end end
  for id, t in pairs(ui_timers) do if t.scope == "level" then ui_timers[id] = nil end end
  for id, t in pairs(tweens) do if t.scope == "level" then tweens[id] = nil end end
  for id, an in pairs(xf_anims) do if an.scope == "level" or an.kind == "object" then xf_anims[id] = nil end end
  local turned_objects = false
  for key in pairs(xf_state) do if key:sub(1, 7) == "object\0" then xf_state[key] = nil turned_objects = true end end
  if turned_objects then raw_host("effect_clear", "") end
  for page, fade in pairs(fades) do if fade.scope == "level" then fades[page] = nil end end
  for name, follow in pairs(following) do cancel(follow.id) following[name] = nil end
  clear_bubbles()
  for name in pairs(object_tweens) do object_tweens[name] = nil end      -- objects belong to the level that ends
  for name in pairs(anim_watch) do anim_watch[name] = nil end
  if cam.follow or cam.tween or cam.used then                -- the next level's camera is the game's
    cam.follow, cam.tween, cam.used = nil, nil, nil
    raw_host("camera_hold", 0, 0, false)
  end
  if next(effects) then
    for name in pairs(effects) do effects[name] = nil end
    raw_host("effect_clear", "")
  end
end
local host = {}
local last_store_frame = 0
-- Every frame on a menu or level screen; now = interface milliseconds.
function host.frame(now)
  if math.type(now) == nil or now < ui_now then return end
  ui_now = now
  -- World ticks stop on pause or return to the menu. Retry a dirty profile there too.
  if now - last_store_frame >= 25000 then
    last_store_frame = now
    if dirty then flush() end
  end
  local due
  for id, t in pairs(ui_timers) do if t.at <= ui_now then due = due or {} due[#due + 1] = id end end
  if due then
    table.sort(due)
    for i = 1, #due do
      local t = ui_timers[due[i]]
      if t then
        if t.every then t.at = ui_now + t.every else ui_timers[due[i]] = nil end
        scoped(t.scope, "ui timer", t.fn)
      end
    end
  end
  step_tweens()
  step_xf()
  step_fades()
  step_glows()
end
function host.level_end()
  if not level then return end
  dispatch("level_end", level)
  clear_level()
  level, level_env, game.level = nil, nil, nil
  flush()
end
function host.level_start(name)
  host.level_end()
  level, game.level = name, name
  level_base = ticks
  level_env = setmetatable({}, { __index = _G })
  local saved = scope
  scope = "level"
  local found = 0
  if run_file("scripts/levels/" .. name .. ".lua", level_env) then found = found + 1 end
  if run_file(name .. "/script.lua", level_env) then found = found + 1 end
  scope = saved
  for _, el in ipairs(xml_declared and xml.elements(name) or {}) do dispatch("xml_element", el.tag, el) end
  dispatch("level_start", name)
  return found
end
function host.tick()
  ticks = ticks + 1
  local due
  for id, t in pairs(timers) do
    if t.at <= ticks then due = due or {} due[#due + 1] = id end
  end
  if due then
    table.sort(due)
    for i = 1, #due do
      local t = timers[due[i]]
      if t then
        if t.every then t.at = ticks + t.every else timers[due[i]] = nil end
        scoped(t.scope, "timer", t.fn)
      end
    end
  end
  local wake
  for co, st in pairs(threads) do
    if st.wake and st.wake <= ticks then wake = wake or {} wake[#wake + 1] = { co = co, id = st.id, epoch = st.epoch } end
  end
  if wake then
    table.sort(wake, function(a, b) return a.id < b.id end)
    for i = 1, #wake do
      local entry = wake[i]
      local st = threads[entry.co]
      if st and st.epoch == entry.epoch then resume(entry.co) end
    end
  end
  step_object_tweens()
  step_anim_watch()
  step_camera()
  dispatch("tick", ticks - level_base)
  if dirty and ticks % 300 == 0 then flush() end
end
host.dispatch = dispatch
host.flush = flush
-- Tab in the console: completes the name before the caret from the script's
-- globals and table fields. Returns "new line\ncandidates" or nil.
-- Completion inside a quoted text: names of the level's objects, doors and actors and its rooms.
local function common_prefix(names)
  local common = names[1]
  for i = 2, #names do
    local n, j = names[i], 0
    while j < #common and j < #n and common:byte(j + 1) == n:byte(j + 1) do j = j + 1 end
    common = common:sub(1, j)
  end
  return common
end
local function complete_quoted(line)
  local quote, partial = line:match("([\"'])([^\"']*)$")
  if not quote then return nil end
  local before = line:sub(1, #line - #partial - 1)
  local count = select(2, before:gsub(quote, ""))
  if count % 2 == 1 then return nil end                   -- the quote closes a text, it does not open one
  local pool, seen = {}, {}
  local function add(n) if not seen[n] then seen[n] = true pool[#pool + 1] = n end end
  for _, n in ipairs(object.list() or {}) do
    add(n)
    local room = n:match("^([^/]+)/")
    if room then add(room) end
  end
  for _, n in ipairs({ "woody", "neighbor", "neighbor2" }) do add(n) end
  local names = {}
  for _, n in ipairs(pool) do if n:sub(1, #partial) == partial then names[#names + 1] = n end end
  if #names == 0 then return nil end
  table.sort(names)
  local common = common_prefix(names)
  local result = before .. quote .. common
  if #names == 1 then result = result .. quote end
  local shown = {}
  for i = 1, math.min(#names, 40) do shown[#shown + 1] = names[i] end
  if #names > 40 then shown[#shown + 1] = "... (" .. #names .. ")" end
  return result .. "\n" .. (#names > 1 and table.concat(shown, "  ") or "")
end
function host.complete(line)
  if type(line) ~= "string" then return nil end
  local quoted = complete_quoted(line)
  if quoted then return quoted end
  local path = line:match("([%a_][%w_%.:]*)$") or (line:match("[%.:]$") and "" or nil)
  if not path then return nil end
  local parts = {}
  for p in (path .. "."):gmatch("([^%.:]*)[%.:]") do parts[#parts + 1] = p end
  local partial = table.remove(parts) or ""
  local env = level_env or _G
  local t = env
  for _, p in ipairs(parts) do
    if type(t) ~= "table" or p == "" then return nil end
    t = t[p]
  end
  if type(t) ~= "table" then return nil end
  local names, seen = {}, {}
  local function collect(tbl)
    for k in pairs(tbl) do
      if type(k) == "string" and not seen[k] and k:sub(1, #partial) == partial and k:match("^[%a_][%w_]*$") then
        seen[k] = true names[#names + 1] = k
      end
    end
  end
  collect(t)
  if t == level_env then collect(_G) end
  if #names == 0 then return nil end
  table.sort(names)
  local common = names[1]
  for i = 2, #names do
    local n, j = names[i], 0
    while j < #common and j < #n and common:byte(j + 1) == n:byte(j + 1) do j = j + 1 end
    common = common:sub(1, j)
  end
  local result = line:sub(1, #line - #partial) .. common
  if #names == 1 then
    local v = t[common]
    if type(v) == "function" then result = result .. "(" elseif type(v) == "table" then result = result .. "." end
  end
  return result .. "\n" .. (#names > 1 and table.concat(names, "  ") or "")
end
-- A line typed in the in-game console. An expression prints its value.
-- Inside a level it runs in the level's environment (its locals are not visible).
function host.console(line)
  if type(line) ~= "string" or line == "" then return end
  -- Reads of unknown names get a hint: a bare word like kit is a variable (nil), not the text "kit".
  local base, warned = level_env or _G, {}
  local env = setmetatable({}, {
    __index = function(_, k)
      local v = base[k]
      if v == nil and type(k) == "string" and not warned[k] then
        warned[k] = true
        raw_log("console: " .. k .. " is not set (nil). If you mean the text, quote it: \"" .. k .. "\"")
      end
      return v
    end,
    __newindex = function(_, k, v) base[k] = v end,
  })
  local fn = rawload("return " .. line, "=console", "t", env)
  local err
  if not fn then fn, err = rawload(line, "=console", "t", env) end
  if not fn then raw_log("console: " .. tostring(err)) return end
  local saved = scope
  scope = level_env and "level" or "global"
  local r = pack(xpcall(fn, function(e) return e end))      -- one line, no stack, in the console
  scope = saved
  if not r[1] then
    raw_log("console: " .. tostring(r[2]))
    local hint = usage_hint(r[2])
    if hint then raw_log("example: " .. hint) end
    return
  end
  if r.n == 2 and type(r[2]) == "function" then
    if not next(usage_of) then index_usage() end
    if usage_of[r[2]] then raw_log("example: " .. usage[usage_of[r[2]]]) return end
  end
  if r.n > 1 then
    local out = {}
    for i = 2, r.n do out[#out + 1] = type(r[i]) == "table" and table.dump(r[i]) or tostring(r[i]) end
    raw_log("= " .. table.concat(out, "  "))
  end
end
function host.init()
  local found = run_file("scripts/init.lua", _G)
  for name in (raw_read("mods/list.txt") or ""):gmatch("[^\n]+") do
    if name:match("^[%w_%-]+$") and run_file("mods/" .. name .. "/scripts/init.lua", _G) then found = true end
  end
  dispatch("game_start")
  return found
end
return host
)LUA";
}
