/*
 ******************************************************************************
 * INCLUDES
 ******************************************************************************
 */
#include "nfc_hal_dpo.h"
#include "nfc_hal_config.h"


/*
 ******************************************************************************
 * LOCAL DATA TYPES
 ******************************************************************************
 */

static bool                 gRfalDpoIsEnabled = true;
static uint8_t              gRfalDpoTableEntries;
static uint8_t              gRfalDpoTableEntry;
static rfalDpoEntry         dpoTable[RFAL_DPO_TABLE_SIZE_MAX] = 
{
  {0xf0, 0x3ff, 0x200},
  {0x40, 0x180, 0},
};
/*
 ******************************************************************************
 * GLOBAL FUNCTIONS
 ******************************************************************************
 */
void rfalDpoInitialize(void)
{
    gRfalDpoTableEntries = 2;
    
    gRfalDpoTableEntry = 0;
  
    hal_nfc_bit_set(6, 0x33, 0x10, 1);
    hal_nfc_set_register(7, 0x32, 0x62, 1);
    hal_nfc_set_register(2, 0x28, 0xf0, 0);
}

/*******************************************************************************/
uint16_t rfalDpoTableWrite(rfalDpoEntry* powerTbl, uint8_t powerTblEntries)
{
    uint8_t entry = 0;
    
    /* check if the table size parameter is too big */
    if( (powerTblEntries) > RFAL_DPO_TABLE_SIZE_MAX)
    {
        return 1;
    }
    
    /* check if the first increase entry is 0xFF */
    if( (powerTblEntries == 0) || (powerTbl == NULL) )
    {
        return 7;
    }
                
    /* check if the entries of the dynamic power table are valid */
    for (entry = 0; entry < powerTblEntries; entry++)
    {
        if(powerTbl[entry].inc < powerTbl[entry].dec)
        {
            return 7;
        }
    }
    
    /* copy the data set  */
    memcpy(&dpoTable, powerTbl, powerTblEntries * sizeof(rfalDpoEntry));
    gRfalDpoTableEntries = powerTblEntries;
    
    if(gRfalDpoTableEntry > powerTblEntries)
    {
        /* Is always greater then zero, otherwise we already returned ERR_PARAM */
        gRfalDpoTableEntry = (powerTblEntries - 1); 
    }
    
    return 0;
}

/*******************************************************************************/
uint16_t rfalDpoTableRead( rfalDpoEntry* tblBuf, uint8_t tblBufEntries, uint8_t* tableEntries )
{
    /* wrong request */
    if( (tblBuf == NULL) || (tblBufEntries < gRfalDpoTableEntries) || (tableEntries == NULL) )
    {
        return 7;
    }
        
    /* Copy the whole Table to the given buffer */
    memcpy(tblBuf, &dpoTable, tblBufEntries);
    *tableEntries = gRfalDpoTableEntries;
    
    return 0;
}

void rfal_dpo_measure(uint16_t* val)
{
  *val = ((hal_nfc_get_register(6, 0x3e, 1) >> 4) & 0x3) | (hal_nfc_get_register(6, 0x3a, 1) << 2);
}

/*******************************************************************************/
uint16_t rfalDpoAdjust( void )
{
    uint16_t     refValue = 0;
    
    /* Check if the Power Adjustment is disabled and                  *
     * if the callback to the measurement method is properly set      */
    if(!gRfalDpoIsEnabled)
    {
        return 7;
    }
      
    /* Ensure a proper measure reference value */
    rfal_dpo_measure(&refValue);

    
    if( refValue >= dpoTable[gRfalDpoTableEntry].inc )
    {   /* Increase the output power */
        /* the top of the table represents the highest amplitude value*/
        if( gRfalDpoTableEntry == 0 )
        {
            /* maximum driver value has been reached */
        }
        else
        {
            /* go up in the table to decrease the driver resistance */
            gRfalDpoTableEntry--;
        }
    }
    else if(refValue <= dpoTable[gRfalDpoTableEntry].dec)
    {   /* decrease the output power */
        /* The bottom is the highest possible value */
        if( (gRfalDpoTableEntry + 1) >= gRfalDpoTableEntries)
        {
            /* minimum driver value has been reached */
        }
        else
        {
            /* go down in the table to increase the driver resistance */
            gRfalDpoTableEntry++;
        }
    }
    else
    {
        /* Fall through to always write dpo and its associated analog configs */
    }
    
    /* Get the new value for RFO resistance form the table and apply the new RFO resistance setting */ 
    hal_nfc_set_register(2, 0x28, dpoTable[gRfalDpoTableEntry].rfoRes, 0);
    if(gRfalDpoTableEntry == 0)
    {
      hal_nfc_set_register(2, 0x29, 0x32, 0);
    }
    else
    {
      hal_nfc_set_register(2, 0x29, 0x20, 0);
    }
    
    return 0;
}

/*******************************************************************************/
rfalDpoEntry* rfalDpoGetCurrentTableEntry( void )
{
    return &dpoTable[gRfalDpoTableEntry];
}

/*******************************************************************************/
void rfalDpoSetEnabled( bool enable )
{
    gRfalDpoIsEnabled = enable;
}

/*******************************************************************************/
bool rfalDpoIsEnabled( void )
{
    return gRfalDpoIsEnabled;
}

