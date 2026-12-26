# The hidden master: Kiyo, the KARATE KING — draft

**Not approved. Do not build.** Written 2026-12-26 for Sasha. Levels and teams are first guesses that nobody has played.

## How it works

- Kiyo is where Crystal has him, deep in Mt. Mortar (`MountMortarB1F`). First comes his battle and the TYROGUE, as now. Talk to him again after leaving the cave and he offers to train a Pokémon.
- Choose a Pokémon and a stat, then win five one-on-one bouts in a row. No bag, no switching. He heals your Pokémon between bouts.
- Win all five and that stat's IV becomes 31. Lose one and that stat starts over. Finished stats stay finished.
- Before the Indigo league he takes one pupil, at Lv 75 or lower, and never another, even if that one is released.
- After it he takes any Pokémon of any level, with the same teams at Lv 100.

## His teams

What a Pokémon faces is what forces that stat to grow: walls for the attacks, hard hitters for the defences, long fights for HP. No single type is super effective against all five foes of any stat.

### HP

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Hariyama | Cross Chop, Knock Off, Rock Tomb, Bulk Up |
| 70 | Wailord | Surf, Ice Beam, Rest, Sleep Talk |
| 72 | Lapras | Surf, Ice Beam, Confuse Ray, Sing |
| 74 | Vaporeon | Surf, Ice Beam, Acid Armor, Rest |
| 76 | Snorlax | Body Slam, Earthquake, Curse, Rest |

### ATTACK

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Golem | Earthquake, Rock Slide, Defense Curl, Rollout |
| 70 | Donphan | Earthquake, Rock Slide, Defense Curl, Rollout |
| 72 | Cloyster | Surf, Ice Beam, Spikes, Protect |
| 74 | Skarmory | Drill Peck, Steel Wing, Spikes, Toxic |
| 76 | Steelix | Earthquake, Iron Tail, Rock Slide, Screech |

### DEFENSE

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Machamp | Cross Chop, Rock Slide, Earthquake, Bulk Up |
| 70 | Ursaring | Slash, Earthquake, Brick Break, Swords Dance |
| 72 | Flygon | Earthquake, Rock Slide, Crunch, Dragon Claw |
| 74 | Salamence | Dragon Claw, Aerial Ace, Earthquake, Dragon Dance |
| 76 | Metagross | Meteor Mash, Earthquake, Rock Slide, Agility |

### SP. ATK

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Umbreon | Faint Attack, Confuse Ray, Moonlight, Toxic |
| 70 | Mantine | Surf, Ice Beam, Confuse Ray, Aerial Ace |
| 72 | Ludicolo | Surf, Giga Drain, Ice Beam, Leech Seed |
| 74 | Milotic | Surf, Ice Beam, Recover, Toxic |
| 76 | Blissey | Seismic Toss, Soft Boiled, Thunder Wave, Ice Beam |

### SP. DEF

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Magneton | Thunderbolt, Tri Attack, Thunder Wave, Metal Sound |
| 70 | Houndoom | Flamethrower, Crunch, Sludge Bomb, Will O Wisp |
| 72 | Starmie | Surf, Thunderbolt, Ice Beam, Recover |
| 74 | Gengar | Shadow Ball, Thunderbolt, Sludge Bomb, Confuse Ray |
| 76 | Alakazam | Psychic, Fire Punch, Ice Punch, Calm Mind |

### SPEED

| Lv | Pokémon | Moves |
|---|---|---|
| 68 | Dodrio | Drill Peck, Tri Attack, Quick Attack, Agility |
| 70 | Persian | Slash, Faint Attack, Aerial Ace, Fake Out |
| 72 | Jolteon | Thunderbolt, Shadow Ball, Quick Attack, Thunder Wave |
| 74 | Crobat | Sludge Bomb, Wing Attack, Confuse Ray, Shadow Ball |
| 76 | Aerodactyl | Rock Slide, Earthquake, Wing Attack, Agility |

## What he says

**He has given TYROGUE, and you come back**

```
You again.
I have thought about our battle.

You won because your POKéMON
trusted you.
That can be sharpened.

I will train one POKéMON.
One. I am a poor teacher of crowds.
```

**He asks which Pokémon, then which stat**

```
Who will it be?

{POKEMON}. Good eyes.
What does it lack?
```

**Before the first bout**

```
Five bouts, one against one.
You stand there and say nothing
but its moves. No bag.

Hwaaarggh!
```

**Between bouts**

```
Breathe. Again.
```

**Before the fifth**

```
This one beats me, too.
```

**Lost a bout**

```
Enough.
It knows now where it breaks.

Come back, and we start over.
```

**Won all five**

```
…

I have nothing left to show it.
Nobody has, not in this.
```

**That stat is already perfect**

```
I can add nothing to that.
```

**Another Pokémon, before the League**

```
No. I have a pupil.
```

**A Pokémon above Lv 75, before the League**

```
It is past me.
There is no lesson in that here.
```

**All six done**

```
Look at it.
I should be asking it for lessons.
```

**After the League**

```
CHAMPION, they tell me.
Then I will stop holding back.

Bring me anyone.
```

## The two hints

**Saffron's Fighting Dojo, Black Belt Hitoshi, after his battle (added to his line)**

```
The strongest of us left. He said a
mountain in JOHTO was quieter.
```

**Route 42, Hiker Benjamin, after his battle (added to his line)**

```
Some nights I hear shouting from
deep in the mountain.

Always the same voice.
```

## Checked (2026-12-26)

- Every move can be learned by that Pokémon at that level in this game (level-up, TM, tutor or egg move).
- Every line fits the text box.
- Not checked: how hard the bouts are, or that the bag can be shut off in an ordinary trainer battle.
- Save space: which Pokémon is the pupil (two story vars at most) and a few flags.

## Open

1. **Healing between bouts.** The first sketch had none. Five Pokémon in a row on one health bar looked close to impossible, so he heals between them.
2. **Breeding.** Eggs can inherit up to three of a parent's IVs. The lead's pick: leave it.
3. **Friday's Lapras** is already perfect and comes earlier. The lead's pick: keep it.
