# Balance

This page describes how the four races are balanced,
and why the race numbers have the values they have.

## The goal

Requirement [R41.8](requirements.md#r41-races) says:

> When two unprotected fresh pawns of two races encounter each other,
> a mutual 1-on-1 fight between the two pawns must be close,
> i.e. the one pawn that survives only does so barely,
> with at most 1% of its health (and shield) left

## The race numbers

These are the numbers from the rules
[`F1.2.CC.4` to `F1.2.CC.9`](requirements.md#fide-requirements)
that matter in such a fight:

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

Race    |Maximum health|Maximum shield|Regeneration              |Attack speed
--------|--------------|--------------|--------------------------|------------
Classic |1.0           |0.0           |None                      |1.0
Kingdom |1.0           |0.0           |None                      |1.0
Rooxx   |0.4           |0.4           |0.1 shield per chess move |1.125
Spawn   |0.5           |0.0           |0.25 health per chess move|1.5

<!-- markdownlint-enable MD013 -->

The movement speeds and the benefits of being protected
do not matter here:
the pawns attack each other from where they stand,
and neither is protected.

## How the numbers were found

For a pawn `A` that fights a pawn `B`:

- `P` is the total of the maximum health and maximum shield of a pawn
- `a` is the attack speed of a pawn, in damage per chess move
- `r` is the regeneration rate of a pawn, in health or shield per chess move

Pawn `A` loses its health and shield at a rate of `a_B - r_A`,
so the time it takes `B` to capture `A` is `P_A / (a_B - r_A)`.
A fight is close when both pawns need the same time to capture the other:

```text
P_A / (a_B - r_A) = P_B / (a_A - r_B)
```

This gives these conditions,
where Classic is the reference, with a health and attack speed of 1.0:

- Classic and Kingdom, which do not regenerate:
  `P_Kingdom * a_Kingdom = 1`
- Spawn against Classic and Spawn against Kingdom:
  `P_Spawn * a_Spawn = 1 - r_Spawn = P_Kingdom * (a_Kingdom - r_Spawn)`.
  Together with the first condition, this is only true
  if Kingdom has the same health and attack speed as Classic
- Rooxx against Classic:
  `P_Rooxx * a_Rooxx = 1 - r_Rooxx`
- Spawn against Rooxx:
  `r_Rooxx * (1 - P_Spawn) = r_Spawn * (1 - P_Rooxx)`

Keeping Spawn as a fragile race, with a health of 0.5
and a health regeneration of 0.25,
and giving Rooxx a total of health and shield of 0.8,
the conditions give a shield regeneration of 0.1 for Rooxx,
an attack speed of 1.125 for Rooxx and an attack speed of 1.5 for Spawn.

## The consequence for Kingdom

Because Spawn regenerates its health during a fight,
a close fight against both Classic and Kingdom is only possible
if an unprotected Kingdom pawn is as strong as a Classic pawn.
Kingdom is different from Classic only when protected,
as it then heals (rule `F1.2.CC.10`).

With a looser goal, for example that the survivor keeps at most 10%,
Kingdom could differ a little from Classic.

## The results

A test simulates all 16 pairings, with the function `simulate_pawn_fight`
in [`src/balance.cpp`](https://github.com/richelbilderbeek/conquer_chess/blob/main/src/balance.cpp),
and checks that each fight is close.
In most pairings, both pawns are captured at the same moment.
When a Rooxx pawn fights a Spawn pawn, the survivor keeps 0.1% to 0.3%.

Before this balancing, the survivor kept up to 61%:

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

Pawns           |Survivor before|Left before|Survivor now|Left now
----------------|---------------|-----------|------------|--------
Classic, Rooxx  |Rooxx          |32%        |None        |0%
Classic, Kingdom|Classic        |25%        |None        |0%
Classic, Spawn  |Classic        |40%        |None        |0%
Rooxx, Kingdom  |Rooxx          |48%        |None        |0%
Rooxx, Spawn    |Rooxx          |61%        |Either      |0.1% to 0.3%
Kingdom, Spawn  |Kingdom        |20%        |None        |0%

<!-- markdownlint-enable MD013 -->

The old numbers were:

- Kingdom: a maximum health of 0.75
- Rooxx: a maximum health of 0.5, a maximum shield of 0.5,
  a shield regeneration of 0.25 and an attack speed of 1.1
- Spawn: an attack speed of 0.9
