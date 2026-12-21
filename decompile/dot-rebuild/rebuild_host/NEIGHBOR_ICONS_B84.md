# Stock HUD thought icons

World text bubbles are separate from the HUD holder. The stock
`dialogs/menu_bubble.xml` panel is at 0/466 and has a frame named
`icon` at 0/0. E:437f70 dispatches the neighbor-icon state, E:435e40
visits the GFX +c0 slot, and G:10011410/1000ff60 swaps or clears this
frame. The ordinary stock plan topics use zero duration and replace
their previous image. Do not invent a timeout.

The stock script's existing topic notifications are surfaced read-only:
Peep's PublishTopic, Mail's NoticeKind::topic, Sofa's live plan topic.
The resolved level/generic icon definition supplies the exact
`gui/bubbles/*.tga` member. For example, Peep's "binoculars" icon is
the authored telephone member, not the result of a guessed filename.
The graphic draws into the existing passive HUD slot and never changes
mouse dispatch, the world clock or the neighbor's behavior. Diagnostic
Pie and unconfirmed mod-specific icon timers are not simulated here.

Portable `engine_neighbor_icons` walks all three supplied stock episodes
through a real script topic. It checks the resulting composited pixels
and proves that the icon does not add a hit target.
