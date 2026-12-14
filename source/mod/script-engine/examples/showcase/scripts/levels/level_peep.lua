log("SHOWCASE L1 loaded")
-- Level 1 (level_peep): the neighbor catches Woody -> mash the space bar; win = the neighbor is stunned for 5 s
-- (camera shake), then he chases Woody from room to room. The other neighbor (neighbor2) asks Woody not to disturb him.
local fx = require("showcase_fx")
local speech = require("speech")
local scene = require("scene")

local used, chasing, spoke = false, false, false

local function chase()
  chasing = true
  run(function()
    while chasing do
      local room = actor.room("woody")
      if room and actor.room("neighbor") ~= room then actor.walk("neighbor", room, 450, 420, true) end
      wait(24)
    end
  end)
end

local function caught(room)
  used = true
  run(function()
    actor.puppet("neighbor") actor.puppet("woody")
    actor.stop("neighbor") actor.stop("woody")
    local result
    fx.mash{ done = function(won) result = won and "won" or "lost" end }
    scene.wait_until(function() return result ~= nil end, 2000)
    if result == "won" then
      log("SHOWCASE L1 mash won")
      actor.play("neighbor", "hurt")
      camera.shake(10, 5000)
      wait(60)
      actor.puppet("neighbor", false) actor.puppet("woody", false)
      log("SHOWCASE L1 chase")
      chase()
    else
      log("SHOWCASE L1 mash lost")
      actor.puppet("neighbor", false) actor.puppet("woody", false)
      used = false
      actor.catch_woody()
    end
  end)
end

on("woody_caught", function(who, room)
  if used then return end
  caught(room)
  return false
end)

on("actor_room", function(name, room)
  if name == "woody" and room == "ancy" and not spoke then
    spoke = true
    speech.say("neighbor2", "Just don't get in my way.", { time = 3000 })
    log("SHOWCASE L1 neighbor2 spoke")
  end
end)

on("level_end", function() chasing = false end)
