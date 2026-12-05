#ifndef COMMANDS_H
#define COMMANDS_H

#include "include/Types.h"
#include "include/Logger.h"
#include "include/Attitude.h"
#include "include/Led.h"
#include <Arduino.h>

/** @brief Maximum number of arguments a single command may carry. */
#define MAX_ARGS 2

/**
 * @brief Represents a parsed command with its associated arguments.
 *
 * Stores the result of a parsed input string, containing the identified
 * command and up to MAX_ARGS optional arguments. Unused argument slots
 * are set to ARG_NONE.
 */
typedef struct {
    command_id cmd;   /**< The command identifier parsed from input. */
    argument_id args[MAX_ARGS]; /** List of read command arguments */
}command_t;

/** 
 * @brief Compile-time check that command_t has no padding (1 byte cmd + MAX_ARGS bytes). 
*/
static_assert(sizeof(command_t) == 1 + MAX_ARGS, "unexpected padding in command_t");

/**
 * @brief Maps a command name string to its corresponding command ID.
 *
 * Used as an entry in the command lookup table to resolve string tokens
 * from parsed input into their associated command_id values.
 */
typedef struct {
    const char *name; /**< Null-terminated string name of the command (e.g. "Help", "Run"). */
    command_id id;    /**< The command_id value associated with this command name. */
} command_lookup;

/**
 * @brief Maps an argument name string to its corresponding argument ID.
 *
 * Used as an entry in the argument lookup table to resolve string tokens
 * from parsed input into their associated argument_id values.
 */
typedef struct {
    const char *name; /**< Null-terminated string name of the argument (e.g. "X", "CW", "Safe"). */
    argument_id id;   /**< The argument_id value associated with this argument name. */
} argument_lookup;

/**
 * @brief Global table of all recognized commands.
 *
 * Its length is given by NUM_COMMANDS. Matching is case-sensitive.
 */
extern command_lookup command_table[];

/**
 * @brief Global table of all recognized arguments.
 *
 * Its length is given by NUM_ARGUMENTS. Matching is case-sensitive.
 */
extern argument_lookup argument_table[];

/** @brief The number of entries in command_table. */
extern const int NUM_COMMANDS;

/** @brief The number of entries in argument_table. */
extern const int NUM_ARGUMENTS;

/**
 * @brief Reads one line of input from Serial into a buffer.
 *
 * Clears @p buf, then reads bytes until a newline or until
 * @p buf_size - 1 bytes have been read (or Serial times out). The
 * newline is not stored, and a trailing carriage return is stripped.
 * The result is always null-terminated.
 *
 * @param buf      Destination buffer for the received line.
 * @param buf_size Total size of @p buf in bytes, including the terminator.
 * @return         true if a non-empty line was read, false if the line was empty.
 */
bool read_input(char* buf, size_t buf_size);

/**
 * @brief Parses a space-delimited command string into a command_t.
 *
 * Tokenizes the input: the first token is matched against command_table
 * and each following token is matched against argument_table, filling
 * @p cmd->args in order. @p cmd is fully initialized on entry
 * (command set to CMD_UNKNOWN, all arguments set to ARG_NONE).
 *
 * Input is copied to a 64-byte buffer (truncated at 63 chars); @p input
 * is not modified. Parsing fails if the input is blank, the command or
 * any argument is unrecognized, or more than MAX_ARGS arguments are
 * given. Emits DEBUG and ERROR messages over Serial.
 *
 * @param input Null-terminated string containing the raw command input to parse.
 * @param cmd   Pointer to a command_t structure to be populated with parsed data.
 * @return      0 on success, -1 on failure.
 */
int parse_command(const char *input, command_t *cmd);

/**
 * @brief Handles and dispatches a parsed command for execution.
 *
 * Takes a fully populated command_t structure and routes it to the
 * appropriate handler based on the command type. 
 *
 * @note Declared but currently not defined; its implementation in the
 *       .cpp is commented out pending the Sprint 2 command rework and full 
 *       hardware handeling. Use commhand_mock() instead. 
 *
 * @param c Pointer to a command_t structure containing the command to handle.
 */
void commhand(command_t *c );

/**
 * @brief Dispatches a parsed command to the mock hardware handlers.
 *
 * Routes by command type:
 * - CMD_RUN:  requires an axis in args[0] (X/Y/Z) and a direction in
 *             args[1] (CC/CW); calls run_wheel_mock().
 * - CMD_STOP: with no argument, calls stop_all_mock(); with an axis in
 *             args[0], calls stop_mock() for that axis.
 * - CMD_HELP: currently returns 5 as a placeholder; help text is not yet
 *             implemented.
 * - CMD_SET:  calls set_mode() with args[0] (e.g. Safe, Standby, Sci).
 *
 * Prints an ERROR message over Serial on an invalid axis or direction.
 *
 * @param c Pointer to a parsed command_t to execute.
 * @return  The handler's return value on success (CMD_HELP returns 5),
 *          or -1 on invalid arguments or an unknown command.
 */
int commhand_mock(command_t *c);

//extern const command_t default_cmd;

#endif