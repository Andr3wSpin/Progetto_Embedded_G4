
/**
 * @file gamepad.h
 * @brief Public interface for BLE gamepad communication.
 *
 * This module manages the BLE connection with the gamepad
 * and provides access to raw HID input reports.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef GAMEPAD_H
#define GAMEPAD_H

#include <stdint.h>

/**
 * @brief Maximum supported HID report payload size in bytes.
 */
#define GAMEPAD_MAX_REPORT_SIZE 10U

/**
 * @brief Raw HID input report received from the gamepad.
 */
typedef struct
{
    uint8_t id;                            /**< HID Report ID. */
    uint8_t length;                        /**< Payload length in bytes. */
    uint8_t data[GAMEPAD_MAX_REPORT_SIZE]; /**< Raw HID payload. */
} GamepadReport;

/**
 * @brief Initializes the gamepad module and starts scanning.
 *
 * @note Successful initialization does not imply that
 *       the gamepad is connected.
 *
 * @return true if initialization succeeds, false otherwise.
 */
bool gamepad_init();

/**
 * @brief Updates the internal gamepad state machine.
 *
 * Handles connection establishment, HID configuration
 * and automatic reconnection.
 *
 * @note Must be called periodically from loop().
 */
void gamepad_update();

/**
 * @brief Checks whether the gamepad is ready.
 *
 * The gamepad is ready when the BLE connection is
 * established and the required HID subscriptions are active.
 *
 * @note This function does not check report freshness.
 *
 * @return true if the gamepad is ready, false otherwise.
 */
bool gamepad_is_ready();

/**
 * @brief Retrieves and consumes the latest unread HID report.
 *
 * Each incoming report overwrites the previously stored report.
 * A stored report can be retrieved only once.
 *
 * @param[out] report Pointer to the destination structure.
 *
 * @return true if a new report is successfully retrieved.
 * @return false if no unread report is available, the gamepad
 *               is not ready or the pointer is null.
 *
 * @note The destination structure remains unchanged on failure.
 */
bool gamepad_get_report(GamepadReport *report);

#endif /* GAMEPAD_H */
