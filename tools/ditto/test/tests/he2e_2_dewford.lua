-- Hoenn end to end, part 2: Petalburg Woods, Roxanne, the Devon goods, Briney, Brawly,
-- Steven's letter, Slateport (the Devon goods for Capt. Stern). Starts from part 1's end state.
test(function()
    he2eLoad(1)
    ke2eAdvanceLimit = 2000
    cmd(16, 0, 24) -- test aid: the lead at Lv 24 (the cap before badge 1 is 25)
    he2eSetMove(0, 0, C.MOVE_WATER_PULSE) -- test aid: a lone starter that can win every fight
    repel()

    -- Petalburg Woods and the Devon researcher
    expect(ke2eTo("RustboroCity", 16, 40), "through Petalburg Woods to Rustboro (" .. where() .. ")")
    he2eRun()
    expect(var(C.VAR_PETALBURG_WOODS_STATE) == 1, "the Woods scene played (" .. var(C.VAR_PETALBURG_WOODS_STATE) .. ")")
    expect(ka1BagCount(C.ITEM_GREAT_BALL) >= 1, "the researcher's GREAT BALL")

    -- Roxanne
    expect(ke2eTo("RustboroCity_Gym", 5, 3), "to Roxanne (" .. where() .. ")")
    ke2eTalk(5, 2); he2eRun()
    he2eShot("2_01_roxanne")
    expect(flag(C.FLAG_BADGE01_GET), "STONE BADGE")
    expect(var(C.VAR_RUSTBORO_CITY_STATE) == 1, "Devon goods stolen next (" .. var(C.VAR_RUSTBORO_CITY_STATE) .. ")")

    -- the thief runs out of Devon; the man asks for help
    expect(ke2eTo("RustboroCity", 23, 22), "outside, at the chase trigger (" .. where() .. ")")
    he2eRun()
    log("rustboro state " .. var(C.VAR_RUSTBORO_CITY_STATE))
    if var(C.VAR_RUSTBORO_CITY_STATE) == 2 then ke2eTo("RustboroCity", 30, 10); he2eRun() end
    log("rustboro state " .. var(C.VAR_RUSTBORO_CITY_STATE) .. " r116 " .. var(C.VAR_ROUTE116_STATE))
    he2eShot("2_02_help")
    expect(var(C.VAR_RUSTURF_TUNNEL_STATE) == 2, "asked to chase the thief")

    -- Route 116, Rusturf Tunnel, the grunt
    ke2eTo("RusturfTunnel", 14, 6)
    he2eRun()
    if var(C.VAR_RUSTBORO_CITY_STATE) ~= 4 then ke2eTalk(14, 5); he2eRun() end
    he2eShot("2_03_grunt")
    expect(var(C.VAR_RUSTBORO_CITY_STATE) == 4, "got the goods back (" .. var(C.VAR_RUSTBORO_CITY_STATE) .. ")")

    -- return them: the Devon man, Mr. Stone, the letter and the PokeNav
    ke2eTo("RustboroCity", 30, 10)
    he2eRun(1500)
    he2eShot("2_04_returned")
    log("rustboro state " .. var(C.VAR_RUSTBORO_CITY_STATE) .. " " .. where())
    expect(ke2eTo("RustboroCity_DevonCorp_3F", 15, 6) or map() == C.MAP_RUSTBORO_CITY_DEVON_CORP_3F, "Devon 3F (" .. where() .. ")")
    ke2eTalk(17, 5); he2eRun(1500)
    expect(flag(C.FLAG_SYS_POKENAV_GET), "got the PokeNav")
    expect(ka1BagCount(C.ITEM_LETTER) == 1, "Steven's LETTER")
    expect(ka1BagCount(C.ITEM_DEVON_GOODS) == 1, "the DEVON GOODS for Stern")

    ke2eHook = he2ePokenavTutorial
    -- out of Rustboro: the rival fight (trigger at the south exit), then Briney
    ke2eTo("RustboroCity", 15, 53); he2eRun(1500)
    expect(flag(C.FLAG_DEFEATED_RIVAL_RUSTBORO), "beat the rival at Rustboro's south exit")
    expect(ke2eTo("Route104_MrBrineysHouse", 5, 7), "to Briney's house (" .. where() .. ")")
    for _ = 1, 5 do
        if map() ~= C.MAP_ROUTE104_MR_BRINEYS_HOUSE then break end
        he2eChase(1); he2eRun(1500)
    end
    he2eShot("2_05_dewford")
    log("after sailing " .. where())
    expect(map() == C.MAP_DEWFORD_TOWN, "arrived in Dewford (" .. where() .. ")")

    -- Brawly
    expect(ke2eTo("DewfordTown_Gym", 4, 4), "to Brawly (" .. where() .. ")")
    ke2eTalk(4, 3); he2eRun(1500)
    expect(flag(C.FLAG_BADGE02_GET), "KNUCKLE BADGE")
    he2eShot("2_06_brawly")

    -- Steven in Granite Cave
    expect(ke2eTo("GraniteCave_StevensRoom", 7, 9), "to Steven (" .. where() .. ")")
    ke2eTalk(7, 8); he2eRun(1500)
    he2eShot("2_07_steven")
    expect(flag(C.FLAG_DELIVERED_STEVEN_LETTER), "letter delivered")
    expect(ka1BagCount(C.ITEM_LETTER) == 0, "the letter is gone")

    -- Briney to Slateport
    ke2eTo("DewfordTown", 12, 10)
    ke2eHook = he2eBrineySlateport
    expect(he2eChase(2), "talked to Briney in Dewford"); he2eRun(1500)
    ke2eHook = nil
    he2eShot("2_08_sailed")
    log("after sailing " .. where())
    expect(map() == C.MAP_ROUTE109, "landed on Route 109 (" .. where() .. ")")
    expect(ke2eTo("SlateportCity", 20, 30), "into Slateport (" .. where() .. ")")
    he2eRun()
    -- the shipyard: Dock sends the player to the museum
    -- test aid: past Lv 28, where a Combusken's new BULK UP would be learned over WATER PULSE in the
    -- middle of the museum's two fights (only A is pressed, and only the first move is used)
    cmd(16, 0, 28); he2eSetMove(0, 0, C.MOVE_WATER_PULSE)
    ke2eTo("SlateportCity_SternsShipyard_1F", 5, 6)
    ke2eTalk(5, 5); he2eRun()
    ke2eTo("SlateportCity_OceanicMuseum_2F", 13, 7)
    ke2eTalk(13, 6); he2eRun(1500)
    he2eShot("2_09_stern")
    expect(ka1BagCount(C.ITEM_DEVON_GOODS) == 0, "goods handed to Stern")
    he2eState("end of part 2")
    he2eSave(2)
end)
