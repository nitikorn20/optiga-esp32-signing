/********************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2024-2025 TESA
 * All rights reserved.</center></h2>
 *
 * This source code and any compilation or derivative thereof is the
 * proprietary information of TESA and is confidential in nature.
 *
 ********************************************************************************
 * Project : OPTIGA Trust M Connectivity Tutorial Series
 ********************************************************************************
 * Module  : Part 2 - Digital Signatures Demo
 * Purpose : Demonstrate hardware-protected ECDSA signing using OPTIGA Trust M.
 * Design  : See blog-02-signing.md for detailed explanation
 ********************************************************************************
 * @file    optiga_demo_signing.c
 * @brief   OPTIGA Trust M signing demo for ESP32
 * @author  TESA Workshop Team
 * @date    January 10, 2026
 * @version 1.0.0
 *
 * @note    Based on OPTIGA Trust M examples adapted for ESP-IDF
 *
 * @see     https://github.com/TESA-Workshops/optiga-esp32-signing
 ********************************************************************************
 * Original Copyright Notice:
 * (c) 2024-2025, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG.  SPDX-License-Identifier: Apache-2.0
 *******************************************************************************/

/* -------------------------------------------------------------------- */
/* Includes                                                             */
/* -------------------------------------------------------------------- */
#include <stdint.h>

#include "esp_log.h"
#include "sdkconfig.h"
#include "optiga_demo_signing.h"
#include "optiga/optiga_crypt.h"

void pal_os_timer_delay_in_milliseconds(uint16_t milliseconds);

// --------------------
// Config
// --------------------
#ifndef OPTIGA_SIGNING_KEY_SLOT
#define OPTIGA_SIGNING_KEY_SLOT CONFIG_OPTIGA_TRUST_M_PRIVKEY_SLOT
#endif

// --------------------
// Globals
// --------------------
static const char *TAG = "SIGN_DEMO";
static volatile optiga_lib_status_t s_crypt_status;

// --------------------
// Helpers
// --------------------
static void optiga_crypt_callback(void *context, optiga_lib_status_t return_status)
{
  (void)context;
  s_crypt_status = return_status;
}

static void log_hex(const char *label, const uint8_t *data, uint16_t len)
{
  ESP_LOGI(TAG, "%s (%u bytes):", label, len);
  ESP_LOG_BUFFER_HEX_LEVEL(TAG, data, len, ESP_LOG_INFO);
}

void optiga_demo_signing(void)
{
  ESP_LOGI(TAG, "[2] Hardware-protected ECDSA signing");

  static const uint8_t digest[32] = {
      0x61, 0xC7, 0xDE, 0xF9, 0x0F, 0xD5, 0xCD, 0x7A, 0x8B, 0x7A, 0x36, 0x41, 0x04, 0xE0, 0x0D, 0x82,
      0x38, 0x46, 0xBF, 0xB7, 0x70, 0xEE, 0xBF, 0x8F, 0x40, 0x25, 0x2E, 0x0A, 0x21, 0x42, 0xAF, 0x9C,
  };

  uint8_t signature[80];
  uint16_t signature_length = sizeof(signature);

  optiga_crypt_t *me = optiga_crypt_create(0, optiga_crypt_callback, NULL);
  if (me == NULL) {
    ESP_LOGE(TAG, "optiga_crypt_create failed");
    return;
  }

  s_crypt_status = OPTIGA_LIB_BUSY;
  optiga_lib_status_t ret = optiga_crypt_ecdsa_sign(
      me,
      digest,
      sizeof(digest),
      OPTIGA_SIGNING_KEY_SLOT,
      signature,
      &signature_length);

  if (ret != OPTIGA_LIB_SUCCESS) {
    ESP_LOGE(TAG, "optiga_crypt_ecdsa_sign returned error: 0x%04X", ret);
    optiga_crypt_destroy(me);
    return;
  }

  while (s_crypt_status == OPTIGA_LIB_BUSY) {
    pal_os_timer_delay_in_milliseconds(10);
  }

  if (s_crypt_status != OPTIGA_LIB_SUCCESS) {
    ESP_LOGE(TAG, "optiga_crypt_ecdsa_sign failed: 0x%04X", s_crypt_status);
    optiga_crypt_destroy(me);
    return;
  }

  log_hex("Signature", signature, signature_length);
  optiga_crypt_destroy(me);
}
