log("SHOWCASE L2 loaded")
-- Level 2: the first catch -> camera shake, score 0, the NEIGHBOR freezes for 2 s (Woody runs away), then YOU
-- play the neighbor for 25 s. Catch Woody = win with the top score; time out = loss.
local state = "idle"            -- idle -> frozen -> control -> done
local timer

local function finish(win)
  if state == "done" then return end
  state = "done"
  if timer then ui.cancel(timer) end
  if win then
    log("SHOWCASE L2 caught Woody: win")
    score.set(100)
    -- hand everything back to the game first: the end sequence waits for the actors' jobs, and a controlled (puppet)
    -- neighbor never finishes his hold job -> the level froze without a result screen
    actor.control("woody")
    actor.puppet("neighbor", false)
    run(function() wait(12) game.win() end)        -- let the hold job go first (the caught question stays vetoed meanwhile)
  else
    log("SHOWCASE L2 timeout: lose")
    actor.control("woody")
    actor.puppet("neighbor", false)
    run(function() wait(12) game.lose() end)
  end
end

local function control_phase()
  state = "control"
  actor.puppet("neighbor", false)
  actor.control("neighbor")
  log("SHOWCASE L2 you control the neighbor")
  local left = 25000
  timer = ui.every(100, function()
    if state ~= "control" then return end
    left = left - 100
    local rn, rw = actor.room("neighbor"), actor.room("woody")
    if rn and rn == rw then
      local nx, ny = actor.pos("neighbor")
      local wx, wy = actor.pos("woody")
      if nx and wx and math.abs(nx - wx) < 110 and math.abs(ny - wy) < 110 then finish(true) return end
    end
    if left <= 0 then finish(false) end
  end)
end

on("woody_caught", function()
  if state == "idle" then
    state = "frozen"
    run(function()
      camera.shake(12, 1500)
      score.set(0)
      actor.puppet("neighbor") actor.stop("neighbor")   -- Woody keeps moving
      wait(24)                                           -- ~2 s
      control_phase()
    end)
    return false
  elseif state == "frozen" then
    return false
  elseif state == "control" then
    finish(true)
    return false
  elseif state == "done" then
    return false                    -- the result is already decided by the script
  end
end)

on("level_end", function() state = "done" if timer then ui.cancel(timer) end end)
