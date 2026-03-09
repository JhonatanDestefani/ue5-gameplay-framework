# UE5 Gameplay Framework

A modular **C++ gameplay framework for Unreal Engine 5.5** focused on combat systems, the Gameplay Ability System (GAS), AI behavior, and UI architecture.

This repository showcases a scalable gameplay architecture designed for action RPG style mechanics using Unreal Engine's Gameplay Ability System.

The project demonstrates:
- Modular GAS-based ability architecture
- Custom damage execution and attribute systems
- AI behavior tree integration
- Gameplay/UI separation using widget controllers
- Projectile, targeting, and combat systems
---

## Technology Stack

- **Engine:** Unreal Engine 5
- **Language:** C++
- **Key modules:** GameplayAbilities, GameplayTags, EnhancedInput, Niagara, AIModule, NavigationSystem, MotionWarping

---

## Architecture Overview

## Ability System Execution Flow

<img width="835" height="1950" alt="Ability-Flow" src="https://github.com/user-attachments/assets/4afc09f0-ca26-45b0-9515-fe7269a3d278" />

### Gameplay Ability System (GAS)

The game uses Unreal's **Gameplay Ability System** for abilities, attributes, and combat:

- **Ability System Component (ASC):** Owned by the character; drives replication and ability execution. Player uses a separate **Player State** ASC for replication; enemies use a component on the character.
- **Attribute Set:** Primary (Strength, Intelligence, Resilience, Vigor), Secondary (Armor, ArmorPen, BlockChance, CritChance/Damage/Resist, Regen, MaxHealth/MaxMana), Vital (Health, Mana), and resistance attributes (Fire, Lightning, Arcane, Physical). Attributes are initialized via **Gameplay Effects (GE)** (DefaultPrimaryAttributes, DefaultSecondaryAttributes, DefaultVitalAttributes).
- **Gameplay Tags:** Central singleton (`FAuraGameplayTags`) defines tags for attributes, inputs, damage types, debuffs, ability cooldowns, combat sockets, and montages. Used for binding input, filtering abilities, and driving UI/feedback.
- **Execution Calculations:** `ExecCalc_Damage` computes final damage from base damage, crits, block, and resistances. Damage types map to resistance tags and debuff tags via `DamageTypesToResistances` and `DamageTypesToDebuffs`.
- **Abilities:** Implemented as `UGameplayAbility` subclasses (e.g. `AuraDamageGameplayAbility`, `AuraProjectileSpell`, `AuraPassiveAbility`). Fire Bolt, Fire Blast, Electrocute, Arcane Shards are offensive; Halo of Protection, Life Siphon, Mana Siphon are passive. Cooldowns are exposed via `WaitCooldownChange` async task and cooldown GE tags.
- **Debuffs:** Applied via GEs and represented with tags (e.g. Burn, Stun). `DebuffNiagaraComponent` and related logic drive visual/behavioral feedback (e.g. burn/stun VFX, movement/input restrictions).

### Character Hierarchy

- **AAuraCharacterBase (abstract):** Base character implementing `IAbilitySystemInterface` and `ICombatInterface`. Holds ASC, AttributeSet, weapon skeletal mesh, motion warping, combat sockets (weapon, hands, tail), attack montages, hit-react and death behavior. Applies default attributes and grants startup abilities/passives. Death triggers dissolve (material + optional weapon dissolve) and delegates (e.g. `OnDeathDelegate`). Replicated state includes stun/burn/shock flags.
- **AAuraCharacter:** Player character; extends base with player-specific setup (e.g. ASC on Player State, input binding, camera/controller).
- **AAuraEnemy:** Enemy character implementing `IEnemyInterface` and `IHighlightInterface`. Uses a widget component for health bar, a Behavior Tree for AI, and level/combat target for difficulty and targeting. Supports highlight for cursor interaction and `SpawnLoot` (Blueprint-implementable). Replicated/callback-driven hit react.

### Combat & Interfaces

- **ICombatInterface:** Contract for combat-relevant data: hit react montage, death, combat socket location, attack montages, blood VFX, minion count, character class, ASC registration/death delegates, weapon mesh, shock state, damage delegate. Used by both player and enemies for consistent combat and VFX binding.
- **IEnemyInterface / IHighlightInterface / PlayerInterface:** Segregate enemy behavior, highlighting, and player-specific logic for cleaner HUD and interaction.

### Input

- **Enhanced Input:** `AuraInputConfig` maps gameplay tags (LMB, RMB, 1–4, passives) to input actions. `AuraInputComponent` (likely an input component subclass) binds these to abilities and UI (e.g. spell menu, block).

### AI

- **Behavior Trees:** Enemies use a `UBehaviorTree` and `AAuraAIController`. `BTServiceFindNearestPlayer` (or similar) provides target acquisition. `IEnemyInterface::SetMoveToLocation` and combat target get/set drive movement and aggression.

### UI

- The menu is intentionally minimal to keep the focus on gameplay systems.
- **Widget controllers:** `AuraWidgetController` base; `OverlayWidgetController` for in-game HUD (e.g. health/mana, abilities); `SpellMenuWidgetController` for spell selection/equip. Controllers expose delegates and data to widgets (e.g. `OnHealthChanged`, `OnMaxHealthChanged` on enemies).

### Rendering & FX

- **Custom depth:** `CUSTOM_DEPTH_RED` / `CUSTOM_DEPTH_BLUE` (and similar) used for outline/highlight (e.g. cursor-over enemies).
- **Collision channels:** `ECC_Projectile`, `ECC_Target`, `ECC_ExcludePlayers` for trace and overlap in combat.
- **Niagara:** Used for blood, burn/stun debuffs, and passive auras (e.g. Halo of Protection, Life/Mana Siphon). `PassiveNiagaraComponent` and `DebuffNiagaraComponent` attach and drive these effects.

### Data Assets

- **CharacterClassInfo:** Per-class defaults (e.g. attributes, abilities).
- **AbilityInfo:** Data used by UI and systems to describe abilities (name, icon, tags, etc.).
- **LootTiers:** Configures loot tables for enemy drops.

---

## Module Layout

- **AbilitySystem:** ASC, AttributeSet, execution calcs, MMCs, abilities (including projectile/passive), async tasks, data (CharacterClassInfo, LootTiers, etc.), debuff/passive Niagara components.
- **Actor:** Projectiles, effect actors, fireball, magic circle, point collection, enemy spawn volumes/points.
- **Character:** Base, player, enemy.
- **Player:** PlayerController, PlayerState (ASC owner for player).
- **UI:** HUD (overlay), widget controllers.
- **Game:** GameMode, GameInstance.
- **Interaction:** Combat, Enemy, Highlight, Player interfaces and their implementations.
- **Input:** Input config and input component.
- **AI:** Controller, behavior tree services.
- **Checkpoint:** CheckPoint, MapEntrance.

- ## Example Ability Flow

Example flow when casting a spell:

1. Player input is received by `AuraPlayerController`
2. Input is routed to `AuraAbilitySystemComponent`
3. Ability is activated via Gameplay Tags
4. Target data is gathered (`TargetDataUnderMouse`)
5. Cost and cooldown are applied
6. Ability logic spawns projectiles or effects
7. `ExecCalc_Damage` computes final damage
8. `AuraAttributeSet` updates attributes
9. UI updates through widget controllers

---

## Build

- **Aura.Build.cs** defines the Aura module and its dependencies. Build the `.uproject` with the Unreal Editor or Unreal Build Tool to compile this module.


Note: This repository focuses on C++ gameplay architecture.
Content assets (Blueprints, Maps, Niagara effects, etc.) are intentionally excluded.
The full playable version can be provided upon request.
