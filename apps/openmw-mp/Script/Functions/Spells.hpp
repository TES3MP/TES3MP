#ifndef OPENMW_SPELLAPI_HPP
#define OPENMW_SPELLAPI_HPP

#define SPELLAPI \
    TES3MP_SCRIPT_FUNCTION("ClearSpellbookChanges",            SpellFunctions::ClearSpellbookChanges),\
    TES3MP_SCRIPT_FUNCTION("ClearSpellsActiveChanges",         SpellFunctions::ClearSpellsActiveChanges),\
    TES3MP_SCRIPT_FUNCTION("ClearCooldownChanges",             SpellFunctions::ClearCooldownChanges),\
    \
    TES3MP_SCRIPT_FUNCTION("GetSpellbookChangesSize",          SpellFunctions::GetSpellbookChangesSize),\
    TES3MP_SCRIPT_FUNCTION("GetSpellbookChangesAction",        SpellFunctions::GetSpellbookChangesAction),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveChangesSize",       SpellFunctions::GetSpellsActiveChangesSize),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveChangesAction",     SpellFunctions::GetSpellsActiveChangesAction),\
    TES3MP_SCRIPT_FUNCTION("GetCooldownChangesSize",           SpellFunctions::GetCooldownChangesSize),\
    \
    TES3MP_SCRIPT_FUNCTION("SetSpellbookChangesAction",        SpellFunctions::SetSpellbookChangesAction),\
    TES3MP_SCRIPT_FUNCTION("SetSpellsActiveChangesAction",     SpellFunctions::SetSpellsActiveChangesAction),\
    \
    TES3MP_SCRIPT_FUNCTION("AddSpell",                         SpellFunctions::AddSpell),\
    TES3MP_SCRIPT_FUNCTION("AddSpellActive",                   SpellFunctions::AddSpellActive),\
    TES3MP_SCRIPT_FUNCTION("AddSpellActiveEffect",             SpellFunctions::AddSpellActiveEffect),\
    TES3MP_SCRIPT_FUNCTION("AddCooldownSpell",                 SpellFunctions::AddCooldownSpell),\
    \
    TES3MP_SCRIPT_FUNCTION("GetSpellId",                       SpellFunctions::GetSpellId),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveId",                SpellFunctions::GetSpellsActiveId),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveDisplayName",       SpellFunctions::GetSpellsActiveDisplayName),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveStackingState",     SpellFunctions::GetSpellsActiveStackingState),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectCount",       SpellFunctions::GetSpellsActiveEffectCount),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectId",          SpellFunctions::GetSpellsActiveEffectId),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectArg",         SpellFunctions::GetSpellsActiveEffectArg),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectMagnitude",   SpellFunctions::GetSpellsActiveEffectMagnitude),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectDuration",    SpellFunctions::GetSpellsActiveEffectDuration),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveEffectTimeLeft",    SpellFunctions::GetSpellsActiveEffectTimeLeft),\
    \
    TES3MP_SCRIPT_FUNCTION("DoesSpellsActiveHavePlayerCaster", SpellFunctions::DoesSpellsActiveHavePlayerCaster),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveCasterPid",         SpellFunctions::GetSpellsActiveCasterPid),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveCasterRefId",       SpellFunctions::GetSpellsActiveCasterRefId),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveCasterRefNum",      SpellFunctions::GetSpellsActiveCasterRefNum),\
    TES3MP_SCRIPT_FUNCTION("GetSpellsActiveCasterMpNum",       SpellFunctions::GetSpellsActiveCasterMpNum),\
    \
    TES3MP_SCRIPT_FUNCTION("GetCooldownSpellId",               SpellFunctions::GetCooldownSpellId),\
    TES3MP_SCRIPT_FUNCTION("GetCooldownStartDay",              SpellFunctions::GetCooldownStartDay),\
    TES3MP_SCRIPT_FUNCTION("GetCooldownStartHour",             SpellFunctions::GetCooldownStartHour),\
    \
    TES3MP_SCRIPT_FUNCTION("SendSpellbookChanges",             SpellFunctions::SendSpellbookChanges),\
    TES3MP_SCRIPT_FUNCTION("SendSpellsActiveChanges",          SpellFunctions::SendSpellsActiveChanges),\
    TES3MP_SCRIPT_FUNCTION("SendCooldownChanges",              SpellFunctions::SendCooldownChanges),\
    \
    TES3MP_SCRIPT_FUNCTION("InitializeSpellbookChanges",     SpellFunctions::InitializeSpellbookChanges)

class SpellFunctions
{
public:

    /**
    * \brief Clear the last recorded spellbook changes for a player.
    *
    * This is used to initialize the sending of new PlayerSpellbook packets.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \return void
    */
    static void ClearSpellbookChanges(unsigned short pid) noexcept;

    /**
    * \brief Clear the last recorded spells active changes for a player.
    *
    * This is used to initialize the sending of new PlayerSpellsActive packets.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \return void
    */
    static void ClearSpellsActiveChanges(unsigned short pid) noexcept;

    /**
    * \brief Clear the last recorded cooldown changes for a player.
    *
    * This is used to initialize the sending of new PlayerCooldown packets.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \return void
    */
    static void ClearCooldownChanges(unsigned short pid) noexcept;

    /**
    * \brief Get the number of indexes in a player's latest spellbook changes.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \return The number of indexes.
    */
    static unsigned int GetSpellbookChangesSize(unsigned short pid) noexcept;

    /**
    * \brief Get the action type used in a player's latest spellbook changes.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \return The action type (0 for SET, 1 for ADD, 2 for REMOVE).
    */
    static unsigned int GetSpellbookChangesAction(unsigned short pid) noexcept;

    /**
    * \brief Get the number of indexes in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \return The number of indexes for spells active changes.
    */
    static unsigned int GetSpellsActiveChangesSize(unsigned short pid) noexcept;

    /**
    * \brief Get the action type used in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \return The action type (0 for SET, 1 for ADD, 2 for REMOVE).
    */
    static unsigned int GetSpellsActiveChangesAction(unsigned short pid) noexcept;

    /**
    * \brief Get the number of indexes in a player's latest cooldown changes.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \return The number of indexes.
    */
    static unsigned int GetCooldownChangesSize(unsigned short pid) noexcept;

    /**
    * \brief Set the action type in a player's spellbook changes.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \param action The action (0 for SET, 1 for ADD, 2 for REMOVE).
    * \return void
    */
    static void SetSpellbookChangesAction(unsigned short pid, unsigned char action) noexcept;

    /**
    * \brief Set the action type in a player's spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param action The action (0 for SET, 1 for ADD, 2 for REMOVE).
    * \return void
    */
    static void SetSpellsActiveChangesAction(unsigned short pid, unsigned char action) noexcept;

    /**
    * \brief Add a new spell to the spellbook changes for a player.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \param spellId The spellId of the spell.
    * \return void
    */
    static void AddSpell(unsigned short pid, const char* spellId) noexcept;

    /**
    * \brief Add a new active spell to the spells active changes for a player,
    *        using the temporary effect values stored so far.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellId The spellId of the spell.
    * \param displayName The displayName of the spell.
    * \param stackingState Whether the spell should stack with other instances of itself.
    * \return void
    */
    static void AddSpellActive(unsigned short pid, const char* spellId, const char* displayName, bool stackingState) noexcept;

    /**
    * \brief Add a new effect to the next active spell that will be added to a player.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param effectId The id of the effect.
    * \param magnitude The magnitude of the effect.
    * \param duration The duration of the effect.
    * \param timeLeft The timeLeft for the effect.
    * \param arg The arg of the effect when applicable, e.g. the skill used for Fortify Skill or the attribute
    *            used for Fortify Attribute.
    * \return void
    */
    static void AddSpellActiveEffect(unsigned short pid, int effectId, double magnitude, double duration, double timeLeft, int arg) noexcept;

    /**
    * \brief Add a new cooldown spell to the cooldown changes for a player.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \param spellId The spellId of the spell.
    * \param startDay The day on which the cooldown starts.
    * \param startHour The hour at which the cooldown starts.
    * \return void
    */
    static void AddCooldownSpell(unsigned short pid, const char* spellId, unsigned int startDay, double startHour) noexcept;

    /**
    * \brief Get the spell id at a certain index in a player's latest spellbook changes.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \param index The index of the spell.
    * \return The spell id.
    */
    static const char *GetSpellId(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the spell id at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The spell id.
    */
    static const char* GetSpellsActiveId(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the spell display name at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The spell display name.
    */
    static const char* GetSpellsActiveDisplayName(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the spell stacking state at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The spell stacking state.
    */
    static bool GetSpellsActiveStackingState(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the number of effects at an index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The number of effects.
    */
    static unsigned int GetSpellsActiveEffectCount(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the id for an effect index at a spell index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellIndex The index of the spell.
    * \param effectIndex The index of the effect.
    * \return The id of the effect.
    */
    static unsigned int GetSpellsActiveEffectId(unsigned short pid, unsigned int spellIndex, unsigned int effectIndex) noexcept;

    /**
    * \brief Get the arg for an effect index at a spell index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellIndex The index of the spell.
    * \param effectIndex The index of the effect.
    * \return The arg of the effect.
    */
    static int GetSpellsActiveEffectArg(unsigned short pid, unsigned int spellIndex, unsigned int effectIndex) noexcept;

    /**
    * \brief Get the magnitude for an effect index at a spell index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellIndex The index of the spell.
    * \param effectIndex The index of the effect.
    * \return The magnitude of the effect.
    */
    static double GetSpellsActiveEffectMagnitude(unsigned short pid, unsigned int spellIndex, unsigned int effectIndex) noexcept;

    /**
    * \brief Get the duration for an effect index at a spell index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellIndex The index of the spell.
    * \param effectIndex The index of the effect.
    * \return The duration of the effect.
    */
    static double GetSpellsActiveEffectDuration(unsigned short pid, unsigned int spellIndex, unsigned int effectIndex) noexcept;

    /**
    * \brief Get the time left for an effect index at a spell index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param spellIndex The index of the spell.
    * \param effectIndex The index of the effect.
    * \return The time left for the effect.
    */
    static double GetSpellsActiveEffectTimeLeft(unsigned short pid, unsigned int spellIndex, unsigned int effectIndex) noexcept;

    /**
    * \brief Check whether the spell at a certain index in a player's latest spells active changes has a player
    *        as its caster.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return Whether a player is the caster of the spell.
    */
    static bool DoesSpellsActiveHavePlayerCaster(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the player ID of the caster of the spell at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The player ID of the caster.
    */
    static int GetSpellsActiveCasterPid(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the refId of the actor caster of the spell at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The refId of the caster.
    */
    static const char* GetSpellsActiveCasterRefId(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the refNum of the actor caster of the spell at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The refNum of the caster.
    */
    static unsigned int GetSpellsActiveCasterRefNum(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the mpNum of the actor caster of the spell at a certain index in a player's latest spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param index The index of the spell.
    * \return The mpNum of the caster.
    */
    static unsigned int GetSpellsActiveCasterMpNum(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the spell id at a certain index in a player's latest cooldown changes.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \param index The index of the cooldown spell.
    * \return The spell id.
    */
    static const char* GetCooldownSpellId(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the starting day of the cooldown at a certain index in a player's latest cooldown changes.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \param index The index of the cooldown spell.
    * \return The starting day of the cooldown.
    */
    static unsigned int GetCooldownStartDay(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the starting hour of the cooldown at a certain index in a player's latest cooldown changes.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \param index The index of the cooldown spell.
    * \return The starting hour of the cooldown.
    */
    static double GetCooldownStartHour(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Send a PlayerSpellbook packet with a player's recorded spellbook changes.
    *
    * \param pid The player ID whose spellbook changes should be used.
    * \param sendToOtherPlayers Whether this packet should be sent to players other than the
    *                           player attached to the packet (false by default).
    * \param skipAttachedPlayer Whether the packet should skip being sent to the player attached
    *                           to the packet (false by default).
    * \return void
    */
    static void SendSpellbookChanges(unsigned short pid, bool sendToOtherPlayers, bool skipAttachedPlayer) noexcept;

    /**
    * \brief Send a PlayerSpellsActive packet with a player's recorded spells active changes.
    *
    * \param pid The player ID whose spells active changes should be used.
    * \param sendToOtherPlayers Whether this packet should be sent to players other than the
    *                           player attached to the packet (false by default).
    * \param skipAttachedPlayer Whether the packet should skip being sent to the player attached
    *                           to the packet (false by default).
    * \return void
    */
    static void SendSpellsActiveChanges(unsigned short pid, bool sendToOtherPlayers, bool skipAttachedPlayer) noexcept;

    /**
    * \brief Send a PlayerCooldowns packet with a player's recorded cooldown changes.
    *
    * \param pid The player ID whose cooldown changes should be used.
    * \return void
    */
    static void SendCooldownChanges(unsigned short pid) noexcept;

    // All methods below are deprecated versions of methods from above

    static void InitializeSpellbookChanges(unsigned short pid) noexcept;

private:

};

#endif //OPENMW_SPELLAPI_HPP
