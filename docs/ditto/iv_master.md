# The hidden master: Kiyo, the KARATE KING

Approved by Sasha and built on 2026-12-26 (`src/ditto_master.c`, `MountMortarB1F`). Nobody has played the bouts yet: their difficulty is a guess. The `kmst_*` tests read the teams from the tables below, so change both together.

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

**Added while building, not yet seen by Sasha**

```
{POKEMON}, and no other after it.
Is that your choice?

That one has to hatch first.
```

The first is a yes/no question before he takes his one pupil; the second is for an egg.

## As built

- Every move can be learned by that Pokémon at that level in this game (level-up, TM, tutor or egg move).
- Every line fits the text box.
- A bout gives no experience, EVs or money, and losing is not a blackout. The Pokémon fights as a healed copy, so its HP, held item and friendship are as before afterwards, and the rest of the party is untouched.
- His Pokémon have perfect IVs and 85 EVs in every stat, and hold nothing. The level cap does not apply in a bout.
- Save space: one story var and three flags already set aside; the save does not grow.
- Not known: how hard the bouts are in real play.

## Decided with it

Breeding still passes on up to three of a parent's IVs, and Friday's Lapras stays perfect (Sasha, 2026-12-26).
