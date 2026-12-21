-- Filled shapes and charts on a menu page.
--
-- The engine has no drawing primitive, but a text element takes any RGB colour, so a filled area is built from
-- rows of the full-block glyph (U+2588) in a tiny font: every row is one coloured text element, one shape = a few
-- dozen of them. Resolution = the font cell (about 3 x 5 px at the default size 4), so edges are slightly stepped.
--
--   local draw = require("draw")
--   draw.rect  (page, name, x, y, w, h, color)                   color = { r, g, b }
--   draw.circle(page, name, cx, cy, r, color)
--   draw.polygon(page, name, { {x,y}, {x,y}, ... }, color)       any simple polygon, filled
--   draw.line  (page, name, x0, y0, x1, y1, color [, thickness])
--   draw.bars  (page, name, values, { x, y, w, h [, max, gap, colors] })   bar chart, bars grow up from y + h
--   draw.plot  (page, name, values, { x, y, w, h [, max, thickness, color, fill] })   line graph (fill = area below)
--   draw.pie   (page, name, values, { cx, cy, r [, colors] })
--   draw.svg   (page, name, svg_text_or_path [, { x, y, w [, h] }])   a vector picture (SVG subset, see the end)
--   draw.clear (page, name)                                     hides everything made under that name
-- Coordinates are page pixels; the page must be open (menu.open + wait until menu.is_open). Drawing again under
-- the same name replaces the shape. Shapes of one page are stacked in the order they were created.
local draw = {}
local BLOCK = "\226\150\136"          -- U+2588 FULL BLOCK
local SIZE = 4
local metrics = {}                    -- font name -> { cw, ch }
local pages = {}                      -- page -> { native generation, row registries, shape groups }
local function page_data(page, create)
  local generation = menu._generation(page)
  local data = pages[page]
  if data and data.generation ~= generation then pages[page], data = nil, nil end
  if not data and create and generation then
    data = { generation = generation, made = {}, groups = {} }
    pages[page] = data
  end
  return data
end

local PALETTE = { {230,60,60}, {240,190,40}, {70,190,90}, {70,140,230}, {170,90,210}, {240,130,40}, {60,200,200}, {200,200,200} }
draw.palette = PALETTE

function draw.size(n) SIZE = math.max(2, math.floor(n)) end

local function font_for()
  local name = "draw_" .. SIZE
  if not font.exists(name) then font.define(name, "Arial", SIZE, false, false) end
  return name
end

-- Cell of one block glyph: the row height is what the engine measures, the width is found by wrapping.
local function cell(page)
  local f = font_for()
  if metrics[f] then return metrics[f], f end
  local probe = "draw_probe"
  if not menu.add_text(page, probe, { x = 0, y = 0, w = 100, h = 10, font = f, text = BLOCK, multiline = true }) then
    error("draw: cannot make text on page '" .. page .. "' (is it open?)", 3)
  end
  local ch = menu.text_height(page, probe) or 6
  local lo, hi = 1, 100
  while lo < hi do                                  -- the most glyphs that stay on one row of 100 px
    local mid = (lo + hi + 1) // 2
    menu.text(page, probe, string.rep(BLOCK, mid))
    if (menu.text_height(page, probe) or 0) <= ch then lo = mid else hi = mid - 1 end
  end
  menu.hide(page, probe)
  metrics[f] = { cw = 100 / lo, ch = ch }
  return metrics[f], f
end

local function registry(page, name)
  local data = page_data(page, true)
  if not data then error("draw: page '" .. page .. "' is not open", 3) end
  local r = data.made[name]
  if not r then r = { rows = {}, pos = {}, used = 0 } data.made[name] = r end
  return r
end

local function begin(page, name)
  local r = registry(page, name)
  r.used = 0
  return r
end

-- One row: a run of `w` pixels at (x, y) in `color`.
local function put(page, r, name, x, y, w, color, m, f)
  local cols = math.max(1, math.floor(w / m.cw + 0.5))
  r.used = r.used + 1
  local el = name .. "#" .. r.used
  local text = string.rep(BLOCK, cols)
  r.pos[r.used] = { math.floor(x), math.floor(y) }
  if r.rows[r.used] and menu.show(page, el, true) then
    menu.move(page, el, math.floor(x), math.floor(y))
    menu.text(page, el, text) menu.color(page, el, color[1], color[2], color[3])
  else
    if not menu.add_text(page, el, { x = math.floor(x), y = math.floor(y), w = math.ceil(cols * m.cw) + 6, h = m.ch,
      font = f, text = text, color = color }) then error("draw: cannot add '" .. el .. "' to page '" .. page .. "'", 3) end
    r.rows[r.used] = el
  end
end

local function finish(page, r)
  for i = r.used + 1, #r.rows do menu.hide(page, r.rows[i]) end
end

function draw.clear(page, name)
  local data = page_data(page, false)
  local r = data and data.made[name]
  if not r then return false end
  r.used = 0 finish(page, r)
  return true
end

-- scan(y) -> sorted list of x crossings for one row centre (or nil); used by every filled shape.
local function fill(page, name, top, bottom, scan, color)
  local m, f = cell(page)
  local r = begin(page, name)
  local y = top
  while y < bottom do
    local xs = scan(y + m.ch / 2)                  -- sorted crossings: spans are (1,2), (3,4), ...
    if xs then
      for i = 1, #xs - 1, 2 do
        if xs[i + 1] > xs[i] then put(page, r, name, xs[i], y, xs[i + 1] - xs[i], color, m, f) end
      end
    end
    y = y + math.max(2, m.ch - 2)                  -- rows overlap a little: the glyph is shorter than its line
  end
  finish(page, r)
  return true
end

function draw.rect(page, name, x, y, w, h, color)
  return fill(page, name, y, y + h, function() return { x, x + w } end, color)
end

function draw.circle(page, name, cx, cy, r, color)
  return fill(page, name, cy - r, cy + r, function(y)
    local d = r * r - (y - cy) * (y - cy)
    if d <= 0 then return nil end
    local s = math.sqrt(d)
    return { cx - s, cx + s }
  end, color)
end

function draw.polygon(page, name, pts, color)
  local top, bottom = math.huge, -math.huge
  for _, p in ipairs(pts) do top = math.min(top, p[2]) bottom = math.max(bottom, p[2]) end
  return fill(page, name, top, bottom, function(y)
    local xs = {}
    for i = 1, #pts do
      local p, q = pts[i], pts[i % #pts + 1]
      if (p[2] <= y and q[2] > y) or (q[2] <= y and p[2] > y) then
        xs[#xs + 1] = p[1] + (y - p[2]) / (q[2] - p[2]) * (q[1] - p[1])
      end
    end
    table.sort(xs)
    return xs                                      -- even-odd fill: concave shapes work too
  end, color)
end

function draw.line(page, name, x0, y0, x1, y1, color, thick)
  thick = (thick or 3) / 2
  local dx, dy = x1 - x0, y1 - y0
  local len = math.sqrt(dx * dx + dy * dy)
  if len < 0.001 then return draw.circle(page, name, x0, y0, thick, color) end
  local nx, ny = -dy / len * thick, dx / len * thick
  return draw.polygon(page, name, { { x0 + nx, y0 + ny }, { x1 + nx, y1 + ny }, { x1 - nx, y1 - ny }, { x0 - nx, y0 - ny } }, color)
end

local function max_of(values, given)
  if given then return given end
  local m = 0
  for _, v in ipairs(values) do m = math.max(m, v) end
  return m > 0 and m or 1
end

function draw.bars(page, name, values, o)
  local colors = o.colors or PALETTE
  local n, gap = #values, o.gap or 6
  local bw = (o.w - gap * (n - 1)) / n
  local top = max_of(values, o.max)
  local ok = true
  for i, v in ipairs(values) do
    local h = o.h * math.max(0, math.min(1, v / top))
    ok = draw.rect(page, name .. "." .. i, o.x + (i - 1) * (bw + gap), o.y + o.h - h, bw, h, colors[(i - 1) % #colors + 1]) and ok
  end
  return ok
end

-- Line graph: segments between the points; fill = colour of the area under the line (drawn first, one rect per column strip).
function draw.plot(page, name, values, o)
  local n = #values
  if n < 2 then return false end
  local top, color = max_of(values, o.max), o.color or PALETTE[4]
  local function pt(i) return o.x + (i - 1) / (n - 1) * o.w, o.y + o.h - o.h * math.max(0, math.min(1, values[i] / top)) end
  if o.fill then
    for i = 1, n - 1 do
      local ax, ay = pt(i) local bx, by = pt(i + 1)
      draw.polygon(page, name .. ".a" .. i, { { ax, ay }, { bx, by }, { bx, o.y + o.h }, { ax, o.y + o.h } }, o.fill)
    end
  end
  for i = 1, n - 1 do
    local ax, ay = pt(i) local bx, by = pt(i + 1)
    draw.line(page, name .. ".l" .. i, ax, ay, bx, by, color, o.thickness or 3)
  end
  return true
end

-- Pie chart: every slice is a polygon fan (fine enough for the cell size).
function draw.pie(page, name, values, o)
  local colors = o.colors or PALETTE
  local sum = 0
  for _, v in ipairs(values) do sum = sum + v end
  if sum <= 0 then return false end
  local a0 = -math.pi / 2
  for i, v in ipairs(values) do
    local a1 = a0 + v / sum * 2 * math.pi
    local steps = math.max(2, math.ceil((a1 - a0) / 0.15))
    local pts = { { o.cx, o.cy } }
    for s = 0, steps do
      local a = a0 + (a1 - a0) * s / steps
      pts[#pts + 1] = { o.cx + math.cos(a) * o.r, o.cy + math.sin(a) * o.r }
    end
    -- a slice wider than a half turn is not convex: split it into two
    if a1 - a0 > math.pi then
      local half = {}
      local mid = a0 + (a1 - a0) / 2
      local function arc(from, to)
        local p = { { o.cx, o.cy } }
        for s = 0, 8 do local a = from + (to - from) * s / 8 p[#p + 1] = { o.cx + math.cos(a) * o.r, o.cy + math.sin(a) * o.r } end
        return p
      end
      draw.polygon(page, name .. "." .. i .. "a", arc(a0, mid), colors[(i - 1) % #colors + 1])
      draw.polygon(page, name .. "." .. i .. "b", arc(mid, a1), colors[(i - 1) % #colors + 1])
    else
      draw.polygon(page, name .. "." .. i, pts, colors[(i - 1) % #colors + 1])
    end
    a0 = a1
  end
  return true
end

-- SVG subset ----------------------------------------------------------------------------------------------------
-- Elements: rect, circle, ellipse, line, polyline, polygon, path (M L H V C S Q T A Z, absolute and relative; arcs
-- become straight lines to their end), g (style is inherited). Attributes: fill, stroke, stroke-width (also in
-- style="..."); "none" switches a part off. Colours: #rgb, #rrggbb, rgb(r,g,b) and common names. The picture is scaled
-- so its viewBox (or width/height) fits opts.w (or opts.h) and is drawn at opts.x, opts.y. Later shapes cover earlier ones.
local NAMES = { black = {0,0,0}, white = {255,255,255}, red = {230,0,0}, green = {0,128,0}, lime = {0,255,0}, blue = {0,0,255},
  yellow = {255,255,0}, orange = {255,165,0}, purple = {128,0,128}, gray = {128,128,128}, grey = {128,128,128},
  cyan = {0,255,255}, magenta = {255,0,255}, brown = {150,75,0}, pink = {255,192,203}, navy = {0,0,128}, gold = {255,215,0},
  silver = {192,192,192}, maroon = {128,0,0}, teal = {0,128,128}, olive = {128,128,0} }
local function colour(v)
  if not v or v == "none" or v == "transparent" then return nil end
  local h = v:match("^#(%x+)$")
  if h and #h == 3 then return { tonumber(h:sub(1,1), 16) * 17, tonumber(h:sub(2,2), 16) * 17, tonumber(h:sub(3,3), 16) * 17 } end
  if h and #h >= 6 then return { tonumber(h:sub(1,2), 16), tonumber(h:sub(3,4), 16), tonumber(h:sub(5,6), 16) } end
  local r, g, b = v:match("^rgb%(%s*(%d+)%s*,%s*(%d+)%s*,%s*(%d+)")
  if r then return { tonumber(r), tonumber(g), tonumber(b) } end
  return NAMES[v:lower()]
end
local function attrs(tag)
  local a = {}
  for k, v in tag:gmatch('([%w_:%-]+)%s*=%s*"([^"]*)"') do a[k] = v end
  if a.style then for k, v in a.style:gmatch("([%w%-]+)%s*:%s*([^;]+)") do a[k] = v end end
  return a
end
local function nums(s)
  local out = {}
  for n in (s or ""):gmatch("[%+%-]?%d*%.?%d+") do out[#out + 1] = tonumber(n) end
  return out
end

-- A path "d" flattened into rings: a list of point lists with .closed.
local function flatten(d)
  local rings, cur, x, y, sx, sy = {}, nil, 0, 0, 0, 0
  local function start(nx, ny) cur = { { nx, ny }, closed = false } rings[#rings + 1] = cur x, y, sx, sy = nx, ny, nx, ny end
  local function line(nx, ny) if not cur then start(x, y) end cur[#cur + 1] = { nx, ny } x, y = nx, ny end
  local function cubic(x1, y1, x2, y2, x3, y3)
    local x0, y0 = x, y
    for i = 1, 12 do
      local t = i / 12 local u = 1 - t
      line(u*u*u*x0 + 3*u*u*t*x1 + 3*u*t*t*x2 + t*t*t*x3, u*u*u*y0 + 3*u*u*t*y1 + 3*u*t*t*y2 + t*t*t*y3)
    end
  end
  local previous, control_x, control_y
  local function quad(qx, qy, ex, ey)
    cubic(x + 2/3 * (qx - x), y + 2/3 * (qy - y), ex + 2/3 * (qx - ex), ey + 2/3 * (qy - ey), ex, ey)
    previous, control_x, control_y = "q", qx, qy
  end
  for cmd, args in d:gmatch("([MmLlHhVvCcSsQqTtAaZz])([^MmLlHhVvCcSsQqTtAaZz]*)") do
    local n, c = nums(args), cmd:lower()
    local rel = cmd == c
    local function bx() return rel and x or 0 end
    local function by() return rel and y or 0 end
    if c ~= "c" and c ~= "s" and c ~= "q" and c ~= "t" then previous = nil end
    if c == "z" then
      if cur then cur.closed = true end
      x, y, cur = sx, sy, nil
    elseif c == "m" then
      for i = 1, #n - 1, 2 do
        if i == 1 then start(n[i] + bx(), n[i + 1] + by()) else line(n[i] + bx(), n[i + 1] + by()) end
      end
    elseif c == "l" then for i = 1, #n - 1, 2 do line(n[i] + bx(), n[i + 1] + by()) end
    elseif c == "h" then for i = 1, #n do line(n[i] + bx(), y) end
    elseif c == "v" then for i = 1, #n do line(x, n[i] + by()) end
    elseif c == "c" then
      for i = 1, #n - 5, 6 do
        local ax, ay = bx(), by()
        local x2, y2 = n[i+2] + ax, n[i+3] + ay
        cubic(n[i] + ax, n[i+1] + ay, x2, y2, n[i+4] + ax, n[i+5] + ay)
        previous, control_x, control_y = "c", x2, y2
      end
    elseif c == "s" then
      for i = 1, #n - 3, 4 do
        local ax, ay = bx(), by()
        local x2, y2 = n[i] + ax, n[i+1] + ay
        local x1, y1 = x, y
        if previous == "c" then x1, y1 = 2*x-control_x, 2*y-control_y end
        cubic(x1, y1, x2, y2, n[i+2] + ax, n[i+3] + ay)
        previous, control_x, control_y = "c", x2, y2
      end
    elseif c == "q" then
      for i = 1, #n - 3, 4 do
        local ax, ay = bx(), by()
        quad(n[i] + ax, n[i+1] + ay, n[i+2] + ax, n[i+3] + ay)
      end
    elseif c == "t" then
      for i = 1, #n - 1, 2 do
        local qx, qy = x, y
        if previous == "q" then qx, qy = 2*x-control_x, 2*y-control_y end
        quad(qx, qy, n[i] + bx(), n[i+1] + by())
      end
    elseif c == "a" then for i = 1, #n - 6, 7 do line(n[i+5] + bx(), n[i+6] + by()) end
    end
  end
  return rings
end
draw._flatten, draw._colour = flatten, colour

-- Even-odd fill of several rings at once (holes work).
local function fill_rings(page, name, rings, color)
  local top, bottom = math.huge, -math.huge
  for _, pts in ipairs(rings) do for _, p in ipairs(pts) do top = math.min(top, p[2]) bottom = math.max(bottom, p[2]) end end
  return fill(page, name, top, bottom, function(y)
    local xs = {}
    for _, pts in ipairs(rings) do
      for i = 1, #pts do
        local p, q = pts[i], pts[i % #pts + 1]
        if (p[2] <= y and q[2] > y) or (q[2] <= y and p[2] > y) then xs[#xs + 1] = p[1] + (y - p[2]) / (q[2] - p[2]) * (q[1] - p[1]) end
      end
    end
    table.sort(xs)
    return xs
  end, color)
end

local function shape_rings(kind, a)
  local function n(k, d) return tonumber(a[k]) or d end
  if kind == "rect" then
    local x, y, w, h = n("x", 0), n("y", 0), n("width", 0), n("height", 0)
    return { { { x, y }, { x + w, y }, { x + w, y + h }, { x, y + h }, closed = true } }
  elseif kind == "circle" or kind == "ellipse" then
    local cx, cy, rx, ry = n("cx", 0), n("cy", 0), n("rx", n("r", 0)), n("ry", n("r", 0))
    local pts = { closed = true }
    for i = 0, 35 do local t = i / 36 * 2 * math.pi pts[#pts + 1] = { cx + math.cos(t) * rx, cy + math.sin(t) * ry } end
    return { pts }
  elseif kind == "line" then
    return { { { n("x1", 0), n("y1", 0) }, { n("x2", 0), n("y2", 0) }, closed = false } }
  elseif kind == "polygon" or kind == "polyline" then
    local v, pts = nums(a.points), { closed = kind == "polygon" }
    for i = 1, #v - 1, 2 do pts[#pts + 1] = { v[i], v[i + 1] } end
    return { pts }
  elseif kind == "path" then
    return flatten(a.d or "")
  end
end

-- Primitives ----------------------------------------------------------------------------------------------------
-- A shape is a list of primitives { rings = {...}, fill = {r,g,b}|nil, stroke = {r,g,b}|nil, width = n }.
local function to_colour(v)
  if type(v) == "table" then return { v[1] or 0, v[2] or 0, v[3] or 0 } end
  return colour(v)
end

local function parse_svg(src)
  local ra = attrs(src:match("<svg[^>]*>") or "")
  local vb = nums(ra.viewBox)
  local view = { vb[1] or 0, vb[2] or 0, vb[3] or tonumber(ra.width) or 100, vb[4] or tonumber(ra.height) or 100 }
  local prims, groups = {}, { { fill = "#000000", width = 1 } }
  for slash, body in src:gmatch("<(/?)([%w:]+[^>]*)>") do
    local kind = body:match("^([%w:]+)")
    if slash == "/" then
      if kind == "g" and #groups > 1 then groups[#groups] = nil end
    elseif kind ~= "svg" then
      local a = attrs(body)
      local top = groups[#groups]
      local st = { fill = a.fill or top.fill, stroke = a.stroke or top.stroke, width = tonumber(a["stroke-width"]) or top.width }
      if kind == "g" then
        if not body:find("/%s*$") then groups[#groups + 1] = st end
      else
        local rings = shape_rings(kind, a)
        if rings then
          local f = colour(st.fill)
          if kind == "line" or kind == "polyline" then f = nil end
          prims[#prims + 1] = { rings = rings, fill = f, stroke = colour(st.stroke), width = st.width }
        end
      end
    end
  end
  return prims, view
end

-- A Lua table shape: { viewBox = {x,y,w,h}, fill = colour, stroke = colour, width = n,
--   { "rect", x=, y=, w=, h= }, { "circle", cx=, cy=, r= }, { "ellipse", cx=, cy=, rx=, ry= }, { "line", x1=, y1=, x2=, y2= },
--   { "polygon", points = { {x,y}, ... } }, { "polyline", points = ... }, { "path", d = "M0 0 L10 0 ..." } }
-- Every entry may carry its own fill / stroke / width; colours are { r, g, b } or any SVG colour text.
local function parse_table(spec)
  local prims = {}
  for i, e in ipairs(spec) do
    local kind = e[1] or e.type
    local a = { x = e.x, y = e.y, width = e.w or e.width, height = e.h or e.height, cx = e.cx, cy = e.cy, r = e.r, rx = e.rx, ry = e.ry,
                x1 = e.x1, y1 = e.y1, x2 = e.x2, y2 = e.y2, d = e.d }
    if e.points then
      local flat = {}
      for _, p in ipairs(e.points) do if type(p) == "table" then flat[#flat + 1] = p[1] flat[#flat + 1] = p[2] else flat[#flat + 1] = p end end
      a.points = table.concat(flat, " ")
    end
    local rings = shape_rings(kind, a)
    if not rings then error("vector: entry " .. i .. " has an unknown kind '" .. tostring(kind) .. "'", 3) end
    local f
    if e.fill == false then f = nil elseif e.fill ~= nil then f = to_colour(e.fill) elseif spec.fill ~= nil then f = to_colour(spec.fill) else f = { 255, 255, 255 } end
    local s = to_colour(e.stroke or spec.stroke)
    if kind == "line" or kind == "polyline" then f = nil end
    prims[#prims + 1] = { rings = rings, fill = f, stroke = s, width = e.line or spec.width or 1 }
  end
  local vb = spec.viewBox or { 0, 0, spec.w or 100, spec.h or 100 }
  return prims, vb
end

-- Ready-made shapes by name, plus your own through draw.define(name, shape).
local library = {
  star = { viewBox = { 0, 0, 100, 100 }, fill = "#f0c040", stroke = "#805010", width = 3,
    { "polygon", points = { {50,4}, {62,38}, {97,38}, {69,59}, {80,94}, {50,73}, {20,94}, {31,59}, {3,38}, {38,38} } } },
  heart = { viewBox = { 0, 0, 100, 100 }, fill = "#e03050", { "path", d = "M50 90 C10 60 5 30 25 15 C38 6 48 14 50 24 C52 14 62 6 75 15 C95 30 90 60 50 90 Z" } },
  arrow = { viewBox = { 0, 0, 100, 100 }, fill = "#60a0f0", { "polygon", points = { {5,38}, {60,38}, {60,15}, {95,50}, {60,85}, {60,62}, {5,62} } } },
  cross = { viewBox = { 0, 0, 100, 100 }, fill = "#e03030", { "polygon", points = { {35,5}, {65,5}, {65,35}, {95,35}, {95,65}, {65,65}, {65,95}, {35,95}, {35,65}, {5,65}, {5,35}, {35,35} } } },
  check = { viewBox = { 0, 0, 100, 100 }, fill = "#40c060", { "polygon", points = { {8,55}, {22,41}, {40,59}, {78,15}, {92,29}, {40,87} } } },
  triangle = { viewBox = { 0, 0, 100, 100 }, fill = "#f08030", { "polygon", points = { {50,8}, {95,92}, {5,92} } } },
  circle = { viewBox = { 0, 0, 100, 100 }, fill = "#4090e0", { "circle", cx = 50, cy = 50, r = 48 } },
  square = { viewBox = { 0, 0, 100, 100 }, fill = "#a0a0a0", { "rect", x = 4, y = 4, w = 92, h = 92 } },
}
function draw.define(name, shape)
  if type(name) ~= "string" or name == "" then error("draw.define: name must be text", 2) end
  library[name] = shape
end
function draw.shapes()
  local out = {}
  for k in pairs(library) do out[#out + 1] = k end
  table.sort(out)
  return out
end

local function resolve(src)
  if type(src) == "table" then return parse_table(src) end
  if type(src) ~= "string" then error("vector: a shape table, svg text, a library name or an .svg path expected", 3) end
  if library[src] then
    local s = library[src]
    if type(s) == "table" then return parse_table(s) end
    src = s
  end
  if not src:find("<", 1, true) then
    local text = mod.read(src) or game.read_data(src)
    if not text then error("vector: '" .. src .. "' is not a shape name of the library, not svg text, and not a file in modloader.bnd or gamedata.bnd. Check the spelling of the name or of the .svg path.", 3) end
    src = text
  end
  return parse_svg(src)
end

-- Groups: everything drawn under one name, so it can be moved, hidden and removed as one thing.
local function group(page, name)
  local data = page_data(page, false)
  return data and data.groups[name]
end

function draw.shape(page, name, src, o)
  o = o or {}
  local prims, view = resolve(src)
  local scale = (o.w and o.w / view[3]) or (o.h and o.h / view[4]) or 1
  local ox, oy = o.x or 0, o.y or 0
  local data = page_data(page, true)
  if not data then error("draw: page '" .. page .. "' is not open", 2) end
  if data.groups[name] then draw.remove(page, name) end
  local g = { page = page, name = name, shapes = {}, x = ox, y = oy, w = view[3] * scale, h = view[4] * scale }
  data.groups[name] = g
  local function Tp(ring)
    local out = { closed = ring.closed }
    for i, p in ipairs(ring) do out[i] = { ox + (p[1] - view[1]) * scale, oy + (p[2] - view[2]) * scale } end
    return out
  end
  for idx, pr in ipairs(prims) do
    local f = o.color and (pr.fill and o.color) or pr.fill
    local s = o.stroke_color or pr.stroke
    if f then
      local list = {}
      for _, ring in ipairs(pr.rings) do if #ring >= 3 then list[#list + 1] = Tp(ring) end end
      if #list > 0 then
        local sn = name .. ".f" .. idx
        fill_rings(page, sn, list, f)
        g.shapes[#g.shapes + 1] = sn
      end
    end
    if s then
      local w = math.max(1, (pr.width or 1) * scale)
      for j, ring in ipairs(pr.rings) do
        local pts = Tp(ring)
        for i = 1, #pts - (ring.closed and 0 or 1) do
          local p, q = pts[i], pts[i % #pts + 1]
          local sn = name .. ".s" .. idx .. "_" .. j .. "_" .. i
          draw.line(page, sn, p[1], p[2], q[1], q[2], s, w)
          g.shapes[#g.shapes + 1] = sn
        end
      end
    end
  end
  g.shown = true
  return g
end

local function each_row(g, fn)
  local data = page_data(g.page, false)
  if not data then return end
  for _, sn in ipairs(g.shapes) do
    local r = data.made[sn]
    if r then for i = 1, r.used do fn(r, i) end end
  end
end

-- draw.move(page, name, x, y): the picture's top-left corner goes to (x, y).
function draw.move(page, name, x, y)
  local g = group(page, name)
  if not g then return false end
  local dx, dy = math.floor(x - g.x + 0.5), math.floor(y - g.y + 0.5)
  if dx == 0 and dy == 0 then return true end
  each_row(g, function(r, i)
    local p = r.pos[i]
    p[1], p[2] = p[1] + dx, p[2] + dy
    menu.move(g.page, r.rows[i], p[1], p[2])
  end)
  g.x, g.y = g.x + dx, g.y + dy
  return true
end

function draw.show(page, name, visible)
  local g = group(page, name)
  if not g then return false end
  each_row(g, function(r, i) menu.show(g.page, r.rows[i], visible ~= false) end)
  g.shown = visible ~= false
  return true
end

function draw.remove(page, name)
  local g = group(page, name)
  if not g then return false end
  for _, sn in ipairs(g.shapes) do draw.clear(page, sn) end
  pages[page].groups[name] = nil
  return true
end

function draw.info(page, name)
  local g = group(page, name)
  if not g then return nil end
  return g.x, g.y, g.w, g.h
end

-- draw.svg is draw.shape for SVG text / files (kept as the plain name).
function draw.svg(page, name, src, o) return draw.shape(page, name, src, o) end

return draw
