/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.h

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

#ifndef GLOBAL_H    /* Guard against multiple inclusion */
#define GLOBAL_H


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */
#include <stdint.h>
#include <stdbool.h>

extern uint16_t LED[672];
extern uint16_t LED_IC_NO;
extern uint16_t LED_PCS_NO;
extern uint16_t LED_MAX_PCS_NO;
extern uint8_t temp[40];

extern volatile bool BRT_Flag;

extern const uint16_t TI69601_CURRENT_U_250306P5_L[752];
extern const uint16_t TI69601_CURRENT_U_250306P5_R[752];
extern const uint16_t TI69601_CURRENT_U_C134[672];
extern uint8_t DP_Error[8];
extern uint8_t Power_Fault[1];

// Main-loop heartbeat: the mode LED blinks only while this keeps changing (see TC4_TimerExpired),
// a steady LED means the main program is stuck. Long waits must call HEARTBEAT() or Delay_Ms_Alive().
extern volatile uint32_t main_heartbeat;
#define HEARTBEAT()  (main_heartbeat++)
void Delay_Ms_Alive(uint32_t ms);

// PG1 = TPS259474 (3.3V eFuse U9, M3V3_OUT -> TCON / BL IC) Power Good on PA04.
// Not set up by MCC: PG1_InputInit() must run once at start-up (input + input buffer).
// High = M3V3_OUT >= 3.135V, Low = eFuse off / latched / output low
#define PG1_InputInit()  do { PORT_REGS->GROUP[0].PORT_DIRCLR = ((uint32_t)1U << 4U); \
                              PORT_REGS->GROUP[0].PORT_PINCFG[4] = PORT_PINCFG_INEN_Msk; } while (0)
#define PG1_Get()        (((PORT_REGS->GROUP[0].PORT_IN >> 4U)) & 0x01U)

// PG3 (BL_OCP) = TPS259804 (VLED eFuse U20) Power Good on PC05, same pin as C169.
// C169 sets this pin up in MCC; C134 MCC does not, so BL_OCP_InputInit() must run once at start-up.
#define BL_OCP_InputInit()  do { PORT_REGS->GROUP[2].PORT_DIRCLR = ((uint32_t)1U << 5U); \
                                 PORT_REGS->GROUP[2].PORT_PINCFG[5] = PORT_PINCFG_INEN_Msk; } while (0)
#define BL_OCP_Get()        (((PORT_REGS->GROUP[2].PORT_IN >> 5U)) & 0x01U)

#define FLASH_ADDR_DATA_START     0x000000
#define FLASH_ADDR_SN_START       0x001000
#define FLASH_ADDR_COUNT_START    0x002000
#define FLASH_ADDR_IBL_CUR        0x003000
#define FLASH_ADDR_IDD_CUR        0x003500
#define FLASH_ADDR_DP_ERROR       0x004000
#define FLASH_ADDR_POWER_FAULT    0x005000
#define PF_TOTAL_BYTES     (1*360)

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif


    /* ************************************************************************** */
    /* ************************************************************************** */
    /* Section: Constants                                                         */
    /* ************************************************************************** */
    /* ************************************************************************** */

    /*  A brief description of a section can be given directly below the section
        banner.
     */


    /* ************************************************************************** */
    /** Descriptive Constant Name

      @Summary
        Brief one-line summary of the constant.
    
      @Description
        Full description, explaining the purpose and usage of the constant.
        <p>
        Additional description in consecutive paragraphs separated by HTML 
        paragraph breaks, as necessary.
        <p>
        Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.
    
      @Remarks
        Any additional remarks
     */
#define EXAMPLE_CONSTANT 0


    // *****************************************************************************
    // *****************************************************************************
    // Section: Data Types
    // *****************************************************************************
    // *****************************************************************************

    /*  A brief description of a section can be given directly below the section
        banner.
     */


    // *****************************************************************************

    /** Descriptive Data Type Name

      @Summary
        Brief one-line summary of the data type.
    
      @Description
        Full description, explaining the purpose and usage of the data type.
        <p>
        Additional description in consecutive paragraphs separated by HTML 
        paragraph breaks, as necessary.
        <p>
        Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.

      @Remarks
        Any additional remarks
        <p>
        Describe enumeration elements and structure and union members above each 
        element or member.
     */



    // *****************************************************************************
    // *****************************************************************************
    // Section: Interface Functions
    // *****************************************************************************
    // *****************************************************************************

    /*  A brief description of a section can be given directly below the section
        banner.
     */

    // *****************************************************************************
    /**
      @Function
        int ExampleFunctionName ( int param1, int param2 ) 

      @Summary
        Brief one-line description of the function.

      @Description
        Full description, explaining the purpose and usage of the function.
        <p>
        Additional description in consecutive paragraphs separated by HTML 
        paragraph breaks, as necessary.
        <p>
        Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.

      @Precondition
        List and describe any required preconditions. If there are no preconditions,
        enter "None."

      @Parameters
        @param param1 Describe the first parameter to the function.
    
        @param param2 Describe the second parameter to the function.

      @Returns
        List (if feasible) and describe the return values of the function.
        <ul>
          <li>1   Indicates an error occurred
          <li>0   Indicates an error did not occur
        </ul>

      @Remarks
        Describe any special behavior not described above.
        <p>
        Any additional remarks.

      @Example
        @code
        if(ExampleFunctionName(1, 2) == 0)
        {
            return 3;
        }
     */



    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
