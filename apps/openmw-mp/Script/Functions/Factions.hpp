#ifndef OPENMW_FACTIONAPI_HPP
#define OPENMW_FACTIONAPI_HPP

#define FACTIONAPI \
    TES3MP_SCRIPT_FUNCTION("ClearFactionChanges",      FactionFunctions::ClearFactionChanges),\
    \
    TES3MP_SCRIPT_FUNCTION("GetFactionChangesSize",    FactionFunctions::GetFactionChangesSize),\
    TES3MP_SCRIPT_FUNCTION("GetFactionChangesAction",  FactionFunctions::GetFactionChangesAction),\
    \
    TES3MP_SCRIPT_FUNCTION("GetFactionId",             FactionFunctions::GetFactionId),\
    TES3MP_SCRIPT_FUNCTION("GetFactionRank",           FactionFunctions::GetFactionRank),\
    TES3MP_SCRIPT_FUNCTION("GetFactionExpulsionState", FactionFunctions::GetFactionExpulsionState),\
    TES3MP_SCRIPT_FUNCTION("GetFactionReputation",     FactionFunctions::GetFactionReputation),\
    \
    TES3MP_SCRIPT_FUNCTION("SetFactionChangesAction",  FactionFunctions::SetFactionChangesAction),\
    TES3MP_SCRIPT_FUNCTION("SetFactionId",             FactionFunctions::SetFactionId),\
    TES3MP_SCRIPT_FUNCTION("SetFactionRank",           FactionFunctions::SetFactionRank),\
    TES3MP_SCRIPT_FUNCTION("SetFactionExpulsionState", FactionFunctions::SetFactionExpulsionState),\
    TES3MP_SCRIPT_FUNCTION("SetFactionReputation",     FactionFunctions::SetFactionReputation),\
    \
    TES3MP_SCRIPT_FUNCTION("AddFaction",               FactionFunctions::AddFaction),\
    \
    TES3MP_SCRIPT_FUNCTION("SendFactionChanges",       FactionFunctions::SendFactionChanges),\
    \
    TES3MP_SCRIPT_FUNCTION("InitializeFactionChanges", FactionFunctions::InitializeFactionChanges)

class FactionFunctions
{
public:

    /**
    * \brief Clear the last recorded faction changes for a player.
    *
    * This is used to initialize the sending of new PlayerFaction packets.
    *
    * \param pid The player ID whose faction changes should be used.
    * \return void
    */
    static void ClearFactionChanges(unsigned short pid) noexcept;

    /**
    * \brief Get the number of indexes in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \return The number of indexes.
    */
    static unsigned int GetFactionChangesSize(unsigned short pid) noexcept;

    /**
    * \brief Get the action type used in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \return The action type (0 for RANK, 1 for EXPULSION, 2 for REPUTATION).
    */
    static unsigned char GetFactionChangesAction(unsigned short pid) noexcept;

    /**
    * \brief Get the factionId at a certain index in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param index The index of the faction.
    * \return The factionId.
    */
    static const char *GetFactionId(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the rank at a certain index in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param index The index of the faction.
    * \return The rank.
    */
    static int GetFactionRank(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the expulsion state at a certain index in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param index The index of the faction.
    * \return The expulsion state.
    */
    static bool GetFactionExpulsionState(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the reputation at a certain index in a player's latest faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param index The index of the faction.
    * \return The reputation.
    */
    static int GetFactionReputation(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Set the action type in a player's faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param action The action (0 for RANK, 1 for EXPULSION, 2 for REPUTATION).
    * \return void
    */
    static void SetFactionChangesAction(unsigned short pid, unsigned char action) noexcept;

    /**
    * \brief Set the factionId of the temporary faction stored on the server.
    *
    * \param factionId The factionId.
    * \return void
    */
    static void SetFactionId(const char* factionId) noexcept;

    /**
    * \brief Set the rank of the temporary faction stored on the server.
    *
    * \param rank The rank.
    * \return void
    */
    static void SetFactionRank(unsigned int rank) noexcept;

    /**
    * \brief Set the expulsion state of the temporary faction stored on the server.
    *
    * \param expulsionState The expulsion state.
    * \return void
    */
    static void SetFactionExpulsionState(bool expulsionState) noexcept;

    /**
    * \brief Set the reputation of the temporary faction stored on the server.
    *
    * \param reputation The reputation.
    * \return void
    */
    static void SetFactionReputation(int reputation) noexcept;

    /**
    * \brief Add the server's temporary faction to the faction changes for a player.
    *
    * In the process, the server's temporary faction will automatically be cleared so a new one
    * can be set up.
    *
    * \param pid The player ID whose faction changes should be used.
    * \return void
    */
    static void AddFaction(unsigned short pid) noexcept;

    /**
    * \brief Send a PlayerFaction packet with a player's recorded faction changes.
    *
    * \param pid The player ID whose faction changes should be used.
    * \param sendToOtherPlayers Whether this packet should be sent to players other than the
    *                           player attached to the packet (false by default).
    * \param skipAttachedPlayer Whether the packet should skip being sent to the player attached
    *                           to the packet (false by default).
    * \return void
    */
    static void SendFactionChanges(unsigned short pid, bool sendToOtherPlayers, bool skipAttachedPlayer) noexcept;

    // All methods below are deprecated versions of methods from above

    static void InitializeFactionChanges(unsigned short pid) noexcept;

};

#endif //OPENMW_FACTIONAPI_HPP
