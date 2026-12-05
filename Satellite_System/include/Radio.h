#ifndef RADIO_H
#define RADIO_H

/**
 * @file Radio.h
 * @brief RFM69 radio interface for ground station / satellite communication.
 *
 * Declares the pin assignments, radio configuration, packet formats, and
 * functions used to initialize the RFM69 radio on either end of the link,
 * build command packets from parsed commands, and validate and execute
 * received command packets.
 */

#include "include/Types.h"
#include "include/Comhand.h"
#include <SPI.h>
#include <RH_RF69.h>
#include <RHReliableDatagram.h>

// ******* Pin Assignment for Radio ******* //

/** @brief SPI chip-select pin for the RFM69 (alternate board pin: 15). */
#define RFM69_CS    5 //15

/** @brief RFM69 G0 (DIO0 / interrupt) pin (alternate board pin: 4). */
#define RFM69_G0    2 // 4

/** @brief RFM69 hardware reset pin (alternate board pin: 32). */
#define RFM69_RST   4 //32

/** @brief SPI clock pin (alternate board pin: 14). */
#define SCK         18 //14

/** @brief SPI MISO pin (alternate board pin: 12). */
#define MISO        19 // 12

/** @brief SPI MOSI pin (alternate board pin: 13). */
#define MOSI        23 //13

// ******* Information for Radio Object ******* //

/** @brief Radio carrier frequency in MHz. */
#define RF69_FREQ 433.0

/** @brief Network address of the ground station. */
#define GST_ADDRESS 0x01

/** @brief Network address of the satellite. */
#define SAT_ADDRESS 0x02

// ******* Information for packets ******* //

/**
 * @brief Maximum number of arguments carried in a command packet.
 *
 * Must match MAX_ARGS in Comhand.h.
 */
#define MAX_ARGS 2 

/**
 * @brief Sequence number of the next command packet to be sent.
 *
 * Defined in the .cpp (starts at 0). Incremented by build_packet() when it
 * is passed this variable, and wraps from 255 to 0.
 */
extern uint8_t seqNum;

/**
 * @brief Status codes returned by execute() and reported in resp_packet_t.
 *
 * Use status_text() to convert a code to a human-readable string.
 */
enum status_code : uint8_t {
    STATUS_OK = 0,    /**< Command was valid and executed. */
    STATUS_BAD_LEN,   /**< Received packet had an unexpected length. */
    STATUS_BAD_CMD,   /**< Command ID was not recognized. */
    STATUS_BAD_AXIS,  /**< Axis argument was missing or out of range. */
    STATUS_BAD_DIR,   /**< Direction argument was invalid. */
    STATUS_BAD_MODE,  /**< Mode argument was invalid. */
    STATUS_INTERNAL   /**< Unspecified internal error. */
};

/**
 * @brief Command packet sent from the ground station to the satellite.
 *
 * Carries a sequence number and the raw command and argument IDs from a
 * parsed command_t. Contains no padding (2 + MAX_ARGS bytes).
 */
typedef struct{
    uint8_t seq;              /**< Sequence number identifying this command. */
    uint8_t cmd;              /**< command_id value of the command. */
    uint8_t args[MAX_ARGS];   /**< argument_id values; unused slots are ARG_NONE. */
}cmd_packet_t;

/**
 * @brief Response packet sent back to the ground station as an acknowledgment.
 */
typedef struct{
    uint8_t type;      /**< Message type tag (MSG_RESPONSE). */
    uint8_t seq;       /**< Sequence number of the command being answered. */
    uint8_t status;    /**< status_code describing the outcome. */
    uint8_t result;    /**< Return value from the executed command handler. */
}resp_packet_t;

// a packet used for alerting the ground station of an issue with the Sat
/*
    Commented out to test radio functionality. Can be used later for creating alerts to ground staion
*/
/*
typedef struct{
    uint8_t type;      // MSG_ALERT
    uint8_t code;      // alert_code
    uint8_t value;     // e.g. battery percent
}alert_packet_t;
*/

/** @brief Compile-time check that cmd_packet_t has no padding (2 + MAX_ARGS bytes). */
static_assert(sizeof(cmd_packet_t) == 2 + MAX_ARGS, "cmd_packet_t has padding");

/**
 * @brief Global RFM69 radio driver instance.
 *
 * Constructed from RFM69_CS and RFM69_G0. Initialized by set_up_GST() or
 * set_up_SAT().
 */
extern RH_RF69 rf69;

/**
 * @brief Global reliable-datagram manager wrapping rf69.
 *
 * Provides addressed sends with acknowledgments and retries. Initialized
 * by set_up_GST() or set_up_SAT().
 */
extern RHReliableDatagram rf69_manager;

/**
 * @brief Converts a status code to a human-readable string.
 *
 * @param pack_stat A status_code value (e.g. from execute()).
 * @return          A static, null-terminated description of the status.
 *                  Unrecognized values, and STATUS_INTERNAL, return
 *                  "internal error".
 */
const char* status_text(uint8_t pack_stat);


/**
 * @brief Initializes the radio for the satellite.
 *
 * Same as set_up_GST() in the Ground Station source code except it 
 * does not call SPI.begin() with explicit pins, so the default SPI 
 * pins are used. Performs a manual hardware reset, initializes the 
 * datagram manager, then sets the frequency, transmit power (20 dBm)
 * , and encryption key. Prints progress and errors over Serial.
 *
 * @return 1 on success, 0 if radio initialization failed. A failed
 *         setFrequency() call only prints a message and still returns 1.
 */
int set_up_SAT( void );

/**
 * @brief Builds a command packet from a parsed command.
 *
 * Copies the command ID and all MAX_ARGS arguments from @p cmd into
 * @p pkt, and stamps the packet with @p seqNum, which is then incremented.
 *
 * @param pkt    Packet to populate.
 * @param seqNum Sequence counter, used for this packet and then incremented
 *               (typically the global ::seqNum).
 * @param cmd    Parsed command to encode.
 * @return       true on success, false if @p cmd is null (@p pkt and
 *               @p seqNum are left unchanged).
 */
bool build_packet(cmd_packet_t& pkt, uint8_t& seqNum, const command_t *cmd);

/**
 * @brief Validates and executes a received command packet.
 *
 * Rebuilds a command_t from @p p and checks its arguments:
 * - CMD_RUN:  args[0] must be an axis (X/Y/Z); args[1] must be CC, CW,
 *             or ARG_NONE.
 * - CMD_STOP: args[0] must be ARG_NONE or an axis.
 * - CMD_HELP: no validation.
 * - CMD_SET:  args[0] must be a mode (Safe, Standby, or Sci).
 *
 * If validation passes, the command is run through commhand_mock() and
 * its return value is stored in @p result.
 *
 * @param p      Received command packet.
 * @param result Receives the handler's return value on STATUS_OK. Left
 *               unchanged if validation fails.
 * @return       STATUS_OK on success, or STATUS_BAD_CMD, STATUS_BAD_AXIS,
 *               STATUS_BAD_DIR, or STATUS_BAD_MODE if validation failed.
 */
uint8_t execute(const cmd_packet_t& p, uint8_t& result);

#endif