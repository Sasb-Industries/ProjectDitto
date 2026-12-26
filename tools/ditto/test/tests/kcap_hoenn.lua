-- Badge level cap in Hoenn: at the start (26) and after the third badge (39), both
-- chosen by hand (CHOSEN in gen_level_cap.py). Under and at the cap always obey; above it, sometimes not.
test(function()
    newgame()
    kcapStep("kcap_start", 26)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE02_GET); setflag(C.FLAG_BADGE03_GET)
    kcapStep("kcap_hoenn3", 39)
end)
