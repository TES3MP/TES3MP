#ifndef OPENMW_CELLAPI_HPP
#define OPENMW_CELLAPI_HPP

#include "../Types.hpp"

#define CELLAPI \
    TES3MP_SCRIPT_FUNCTION("GetCellStateChangesSize", CellFunctions::GetCellStateChangesSize),\
    \
    TES3MP_SCRIPT_FUNCTION("GetCellStateType",        CellFunctions::GetCellStateType),\
    TES3MP_SCRIPT_FUNCTION("GetCellStateDescription", CellFunctions::GetCellStateDescription),\
    \
    TES3MP_SCRIPT_FUNCTION("GetCell",                 CellFunctions::GetCell),\
    TES3MP_SCRIPT_FUNCTION("GetExteriorX",            CellFunctions::GetExteriorX),\
    TES3MP_SCRIPT_FUNCTION("GetExteriorY",            CellFunctions::GetExteriorY),\
    TES3MP_SCRIPT_FUNCTION("IsInExterior",            CellFunctions::IsInExterior),\
    \
    TES3MP_SCRIPT_FUNCTION("GetRegion",               CellFunctions::GetRegion),\
    TES3MP_SCRIPT_FUNCTION("IsChangingRegion",        CellFunctions::IsChangingRegion),\
    \
    TES3MP_SCRIPT_FUNCTION("SetCell",                 CellFunctions::SetCell),\
    TES3MP_SCRIPT_FUNCTION("SetExteriorCell",         CellFunctions::SetExteriorCell),\
    \
    TES3MP_SCRIPT_FUNCTION("SendCell",                CellFunctions::SendCell)


class CellFunctions
{
public:

    /**
    * \brief Get the number of indexes in a player's latest cell state changes.
    *
    * \param pid The player ID whose cell state changes should be used.
    * \return The number of indexes.
    */
    static unsigned int GetCellStateChangesSize(unsigned short pid) noexcept;

    /**
    * \brief Get the cell state type at a certain index in a player's latest cell state changes.
    *
    * \param pid The player ID whose cell state changes should be used.
    * \param index The index of the cell state.
    * \return The cell state type (0 for LOAD, 1 for UNLOAD).
    */
    static unsigned int GetCellStateType(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the cell description at a certain index in a player's latest cell state changes.
    *
    * \param pid The player ID whose cell state changes should be used.
    * \param index The index of the cell state.
    * \return The cell description.
    */
    static const char *GetCellStateDescription(unsigned short pid, unsigned int index) noexcept;

    /**
    * \brief Get the cell description of a player's cell.
    *
    * \param pid The player ID.
    * \return The cell description.
    */
    static const char *GetCell(unsigned short pid) noexcept;

    /**
    * \brief Get the X coordinate of the player's exterior cell.
    *
    * \param pid The player ID.
    * \return The X coordinate of the cell.
    */
    static int GetExteriorX(unsigned short pid) noexcept;

    /**
    * \brief Get the Y coordinate of the player's exterior cell.
    *
    * \param pid The player ID.
    * \return The Y coordinate of the cell.
    */
    static int GetExteriorY(unsigned short pid) noexcept;

    /**
    * \brief Check whether the player is in an exterior cell or not.
    *
    * \param pid The player ID.
    * \return Whether the player is in an exterior cell.
    */
    static bool IsInExterior(unsigned short pid) noexcept;

    /**
    * \brief Get the region of the player's exterior cell.
    *
    * A blank value will be returned if the player is in an interior.
    *
    * \param pid The player ID.
    * \return The region.
    */
    static const char *GetRegion(unsigned short pid) noexcept;

    /**
    * \brief Check whether the player's last cell change has involved a region change.
    *
    * \param pid The player ID.
    * \return Whether the player has changed their region.
    */
    static bool IsChangingRegion(unsigned short pid) noexcept;

    /**
    * \brief Set the cell of a player.
    *
    * This changes the cell recorded for that player in the server memory, but does not by itself
    * send a packet.
    *
    * The cell is determined to be an exterior cell if it fits the pattern of a number followed
    * by a comma followed by another number.
    *
    * \param pid The player ID.
    * \param cellDescription The cell description.
    * \return void
    */
    static void SetCell(unsigned short pid, const char *cellDescription) noexcept;

    /**
    * \brief Set the cell of a player to an exterior cell.
    *
    * This changes the cell recorded for that player in the server memory, but does not by itself
    * send a packet.
    *
    * \param pid The player ID.
    * \param x The X coordinate of the cell.
    * \param y The Y coordinate of the cell.
    * \return void
    */
    static void SetExteriorCell(unsigned short pid, int x, int y) noexcept;

    /**
    * \brief Send a PlayerCellChange packet about a player.
    *
    * It is only sent to the affected player.
    *
    * \param pid The player ID.
    * \return void
    */
    static void SendCell(unsigned short pid) noexcept;

};

#endif //OPENMW_CELLAPI_HPP
