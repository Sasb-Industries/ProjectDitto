-- The Lucky Number Show: a number a week; a matching ID wins once that week.
test(function()
    ja3Ready()
    local M = C.MAP_RADIO_TOWER_1F
    ja7Talk(M, 8, 7, KEY.UP); wait(60)
    shot("ja7_lucky_1")
    ja6Mash(5); shot("ja7_lucky_number")
    ja7Mash(20); wait(40)
    shot("ja7_lucky_done")
end)
