-- A help page written in Markdown (menu.markdown). F8 opens or closes it, in the main menu and in a level.
--   help.show(text [, opts])   open the page with your own Markdown; opts as for menu.markdown
--   help.hide()
local help = {}
local PAGE, open = "help", false

local SAMPLE = [[
# How to play

Sneak up on the **neighbor** and *prank* him.

- find a prank object
- wait until he is away
- use it, then hide

> Rank follows the score: 100% is the best.

---
Press `F8` to close.
]]

function help.hide()
  if open then menu.close(PAGE) open = false end
end

function help.show(text, opts)
  help.hide()
  if not menu.open(PAGE, "dialogs/help.xml") then return false end
  open = true
  if text then                                          -- own text; without it the page shows docs/help.md and the logo from help.xml
    local handle, err = menu.markdown(PAGE, "own", text, opts or { x = 24, y = 24, w = 380, size = 14 })
    if not handle then log("help: " .. tostring(err)) end
    return handle ~= nil
  end
  return true
end

on("key_down", function(key)
  if key == "f8" then if open then help.hide() else help.show() end end
end)
on("level_end", function() open = false end)

return help
