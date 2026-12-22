-- Badge level cap in Hoenn: at the start (Roxanne 15 + 10) and after the third badge
-- (Flannery 29 + 10). Under and at the cap always obey; above it, sometimes not.
test(function()
    newgame()
    kcapStep("kcap_start", 25)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE02_GET); setflag(C.FLAG_BADGE03_GET)
    kcapStep("kcap_hoenn3", 39)
end)
