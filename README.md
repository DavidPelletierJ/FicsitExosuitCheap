# FICSIT Exosuit Cheap

An addon for [FICSIT Exosuit](https://github.com/DavidPelletierJ/FicsitExosuit) for players who want the suit without the long grind. Everything unlocks earlier and costs about a quarter as much, in easier parts. The suit, its modules and their strength stay the same.

**Needs FICSIT Exosuit 1.1.0 or newer.** Satisfactory Mod Manager installs it for you.

## Milestones

| Milestone | FICSIT Exosuit | With this addon | Cost with this addon |
|---|---|---|---|
| **FICSIT Exosuit** | Tier 2 | **Tier 1** | 25 Reinforced Iron Plates, 100 Iron Rods, 100 Cables |
| **Mk.2** (+8 slots) | Tier 5 | **Tier 3** | 50 Steel Beams, 50 Steel Pipes, 15 Modular Frames, 25 Rotors |
| **Mk.3** (flight, +8 slots) | Tier 7 | **Tier 5** | 30 Motors, 40 Encased Industrial Beams, 100 Plastic, 100 Rubber |

## Modules

- The suit and its first eight modules only need **Tier 0 parts**: iron plates, rods, screws, wire, cable and Reinforced Iron Plates.
- **Gas Filter** and **Auto-Repair** come with Mk.2 at the latest, and no longer need filters or inhalers to craft.
- **Radiation Shielding** comes with Mk.3 at the latest, and no longer needs Iodine-Infused Filters to craft.
- **Hover Thrusters** and **Boost Jets** use Motors, steel parts, Plastic and Rubber instead of aluminum and computers.
- **Jetpack Thrusters** still come with the Jetpack.
- Crafting takes a quarter of the time.

## MAM research

All 88 research cost less and take a quarter of the time. The first ones use Tier 0 parts, and Mk.5 research uses Tier 5 parts, such as a few Computers and Heavy Modular Frames. Supercomputers, Turbo Motors, Fused Modular Frames and aluminum parts are no longer needed.

## Good to know

- **You can add it to an existing save.** Milestones and research you already finished stay finished. If you finished Mk.2 or Mk.3 before adding it, the modules it moves there unlock a few seconds after loading.
- **Finish a half-paid milestone first.** The parts it asks for change, so parts you already paid in may not count.
- **Too cheap for you?** FICSIT Exosuit 1.2.0 and newer has an Item cost slider in its settings (Mods menu). It raises this addon's costs too.
- **You can remove it again.** What you unlocked should stay, and the rest goes back to the normal costs.
- **Back up your save** before adding or removing any mod, this one included.
- Works in multiplayer and on **Windows dedicated servers**. With FICSIT Exosuit 1.3.0 or newer, everyone gets the host's Item cost setting.

## Changelog

- **1.0.1:** Builds for Windows dedicated servers. Tested in multiplayer.
- **1.0.0:** First release.

## Building from source

1. Set up the Satisfactory modding environment as described in the [SML modding docs](https://docs.ficsit.app/satisfactory-modding/latest/Development/BeginnersGuide/index.html).
2. Clone this repository into the starter project's `Mods` folder as `Mods/FicsitExosuitCheap`, next to [FICSIT Exosuit](https://github.com/DavidPelletierJ/FicsitExosuit) as `Mods/FicsitPowerArmor`.
3. Build the editor once, then package the mod with Alpakit.

All costs are in `Source/FicsitExosuitCheap/Private/FECCosts.cpp`. The addon changes the Exosuit's costs at startup through reflection, so it doesn't have to be rebuilt for every Exosuit update.

## License

[MIT](LICENSE)
