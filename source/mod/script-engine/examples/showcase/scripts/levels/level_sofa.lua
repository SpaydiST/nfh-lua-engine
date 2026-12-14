log("SHOWCASE L3 loaded")
-- Level 3: Woody is fearless (being caught is ignored). The neighbor does his routine until he SEES Woody
-- (same room). Then he runs at him; when Woody leaves the room he runs into the room Woody went to.
-- If Woody is not there he is surprised, looks around and goes back to his routine; if he is, the chase goes on.
local state, seen_room, cooldown, resume_obj = "routine", nil, 0, nil

local function try_play(name, anims)
  for _, a in ipairs(anims) do if pcall(actor.play, name, a) then return a end end
end

-- the game's own catch is ignored; only the one we start ourselves (state "end", after he really caught up) goes through
on("woody_caught", function() if state ~= "end" then return false end end)

-- "Catch Woody" is the neighbor's only routine for the whole chase, like an alarm: the schedule's actions on
-- objects (sit, take a beer ...) are refused until the chase is over. Only "leave" (getting up) is allowed.
local SEATS = { "lir/sofa" }                -- objects that draw the neighbor themselves while he uses them
local function is_seat(o) for _, s in ipairs(SEATS) do if s == o then return true end end end
on("actor_action", function(who, object, action)
  if who ~= "neighbor" or action == "leave" then return end
  if state == "chase" and action == "enter" and not is_seat(object) then return end   -- doors are allowed
  -- after the catch the released schedule would sit him down again (invisible actor + a sofa that draws him far from the sofa)
  if state == "chase" or (state == "end" and is_seat(object)) then return false end
end)

on("actor_room", function(name, room)
  if name == "woody" and state == "chase" then seen_room = room end   -- where Woody went
end)

-- Interrupt whatever the schedule was doing. The order matters: first clear the queued schedule step
-- (otherwise he sits down again right after getting up), then play the object's own "leave" so the object
-- stops drawing him; wait until he is a normal, visible actor.
local function seat_of_neighbor()
  local used = actor.using("neighbor")
  if used then return used end
  for _, o in ipairs(SEATS) do
    local a = object.animation(o)
    if a and a:find("^neighbor_") and a ~= "neighbor_leave" then return o end   -- still drawn on the object although "using" is already empty
  end
end

-- the object keeps its own sit animation going after he got up: put it back to the plain picture
local function clear_ghosts()
  local a = actor.anim("neighbor")
  if a == "inv" then return end
  for _, o in ipairs(SEATS) do
    local oa = object.animation(o)
    if oa and oa:find("^neighbor_") and oa ~= "neighbor_leave" then object.anim(o, "ms") end
  end
end

local function drop_routine()
  local used = seat_of_neighbor()
  if used then
    resume_obj = used                       -- the schedule step he was in needs him back there
    actor.leave("neighbor")                 -- plays the object's stand-up once and stops it drawing him
    -- the object's "neighbor_leave" is a 5 s stand-up AND walk-out drawn by the object while the actor is hidden: he would
    -- sit, stand, walk off and pop up again at the sofa. Cut it: the sofa goes back to its plain picture at once and the
    -- real (visible) actor stands where he sat.
    wait(10)                                -- let the stand-up itself play (a second), only then hand over to the real actor
    object.anim(used, "ms")
    pcall(actor.play, "neighbor", "ms0")
    local calm = 0
    -- actor.stop right after the stand-up makes the sofa sit him down AGAIN (hidden actor, sofa draws "sit", then he
    -- jumps up a second time). It needs about a second of calm first.
    for _ = 1, 40 do
      wait(3)
      clear_ghosts()
      if not actor.using("neighbor") and actor.anim("neighbor") ~= "inv" then calm = calm + 1 else calm = 0 end   -- (a sofa ghost is wiped by clear_ghosts, it must not restart the wait)
      if calm >= 4 then break end
    end
  end
  actor.stop("neighbor")                    -- only now clear the queued schedule step (earlier he sat down again)
  clear_ghosts()
end

-- actor.walk only STARTS the walk. Wait for its end (actor_done), or he would be judged while still running.
local walk_done
on("actor_done", function(name, kind, ok) if name == "neighbor" then walk_done = { kind = kind, ok = ok } end end)
local function go_to(room, x, y, max_ticks, abort)
  walk_done = nil
  actor.walk("neighbor", room, x, y, true)
  for _ = 1, math.ceil((max_ticks or 900) / 3) do
    wait(3)
    if walk_done or state ~= "chase" or (abort and abort()) then break end
  end
  return walk_done and walk_done.ok
end

local function same_room() local a, b = actor.room("neighbor"), actor.room("woody") return a and b and a == b end

local function chase()
  state = "chase"
  actor.puppet("neighbor")
  drop_routine()
  seen_room = nil
  log("SHOWCASE L3 sees Woody: chase")
  while state == "chase" do
    clear_ghosts()                                          -- no sitting double while the real one runs
    if seat_of_neighbor() then drop_routine() end          -- never sit down in the middle of a chase
    if same_room() then
      local wx, wy = actor.pos("woody")
      local nx = actor.pos("neighbor")
      if wx and nx and math.abs(wx - nx) > 130 then
        local room = actor.room("woody")
        go_to(room, wx, wy, 60, function() return actor.room("woody") ~= room end)   -- keep re-aiming at Woody while he moves
      else
        if wx and nx then                              -- he has caught up with Woody: the kill (the game's own caught scene)
          log("SHOWCASE L3 neighbor caught Woody")
          state = "end"
          actor.puppet("neighbor", false)               -- a scripted (puppet) neighbor would just stand there
          actor.catch_woody()
          return
        end
        wait(6)
      end
    else
      local target = seen_room or actor.room("woody")
      if not target then wait(6) goto continue end      -- Woody is between rooms
      log("SHOWCASE L3 runs after Woody into " .. tostring(target))
      -- look as soon as he is through the door (not only after running to the middle of the room)
      local cur = actor.room("neighbor")
      local door = cur and cur ~= target and (cur .. "/" .. target)
      if door and object.exists(door) then
        -- through the real door: walks to it, door animations, comes out of the paired door (engine: actor.through)
        local finished = false
        actor.through("neighbor", door, { run = true, timeout = 300, on_done = function() finished = true end })
        for _ = 1, 150 do wait(3) if finished or state ~= "chase" then break end end
        if state ~= "chase" then actor.path_stop("neighbor") end
      else
        go_to(target, 450, 420, 600, function() return actor.room("neighbor") == target end)
      end
      if actor.room("neighbor") == target and not same_room() then actor.stop("neighbor") end
      wait(6)                                    -- look around
      if not same_room() then
        log("SHOWCASE L3 Woody is gone: surprised, back to routine " .. tostring(try_play("neighbor", { "surprise", "shocked", "scared1", "look" })))
        wait(36)
        if resume_obj then                  -- walk back to where the schedule step is, or he would "sit" from across the house
          walk_done = nil
          actor.go("neighbor", resume_obj)
          for _ = 1, 200 do wait(3) if walk_done then break end end
          resume_obj = nil
        end
        actor.puppet("neighbor", false)
        state, cooldown = "routine", 48
      end
      seen_room = nil
    end
    ::continue::
  end
end

-- the sofa re-arms its sit picture by itself for a frame or two while the schedule is cut: look every tick
run(function()
  while true do
    wait(1)
    if state == "chase" then clear_ghosts() end
  end
end)

run(function()
  while true do
    wait(6)
    if cooldown > 0 then cooldown = cooldown - 6
    elseif state == "routine" and same_room() then chase() end   -- while he sits on an object (the object draws him, the actor is hidden) he does not notice Woody
  end
end)

on("level_end", function() state = "end" end)
