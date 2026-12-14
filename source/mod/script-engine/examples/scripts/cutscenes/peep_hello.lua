-- A scene: return a function that gets the steps `c`. Esc skips (every wait is skipped).
return function(c)
  c.wait(0.5)
  c.say("woody", "Let the show begin.", 1.5)
  c.title("Chapter one", 2)
  c.fade_out(0.3)
  c.fade_in(0.3)
end
