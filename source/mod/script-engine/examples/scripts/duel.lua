-- Mini scene on top of scripts/scene.lua: Woody and the neighbor meet in a room, trade lines, then the game
-- itself catches Woody (the level is lost). F9 in a level starts it; duel.play{ room = "lir", object = "lir/sofa",
-- neighbor = "neighbor" } does the same from another script.
local scene = require("scene")
local duel = {}

function duel.busy() return scene.busy() end

function duel.play(opts)
  opts = opts or {}
  local who = opts.neighbor or "neighbor"
  return scene.play(function()
    scene.meet("woody", who, { room = opts.room or "lir", object = opts.object or "lir/sofa" })
    scene.camera("woody")
    scene.dialog({
      { "woody",  "Lovely evening, isn't it?" },
      { who,      "For you it's the last one." },
      { "woody",  "Wait! I can explain!" },
      { who,      "No. You can't." },
    })
    scene.catch()
  end, { name = "duel" })
end

on("key_down", function(key) if key == "f9" then duel.play() end end)

return duel
