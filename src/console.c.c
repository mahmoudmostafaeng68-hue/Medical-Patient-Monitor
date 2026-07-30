/*
 * console.c - Console Implementation
 */

#include "console.h"
#include "../mcal/usart.h"
#include "../lib/ring_buffer.h"
#include "../src/config.h"
#include "../src/vitals.h"
#include "../src/alarm_mgr.h"
#include "../src/monitor_fsm.h"
#include "../src/menu.h"
#include "../src/trends.h"
#include <string.h>
#include <stdlib.h>

/* ===================== Static Variables ===================== */
static RingBuffer_t g_rxBuffer;
static u8 g_rxData[UART_BUFFER_SIZE];
static u8 g_rxLine[UART_BUFFER_SIZE];
static u16 g_lineIndex = 0;
static u8 g_lineComplete = 0;

/* ===================== Private Helpers ===================== */
static void process_command(const char *cmd) {
    /* Simple command parser */
    if (strcmp(cmd, "STATUS") == 0) {
        CON_SendFrame();
    } else if (strcmp(cmd, "SILENCE") == 0) {
        ALM_Silence();
        CON_SendEvent("!EVT,ALARM,SILENCE");
    } else if (strcmp(cmd, "ACK") == 0) {
        ALM_AcknowledgeAll();
        CON_SendEvent("!EVT,ALARM,ACK,ALL");
    } else if (strncmp(cmd, "SET ", 4) == 0) {
        /* Parse SET param value */
        /* Not fully implemented for brevity, but framework is here */
        CON_SendEvent("!EVT,CMD,SET");
    } else if (strcmp(cmd, "TREND?") == 0) {
        TrendSample_t buffer[TREND_RAM_DEPTH];
        u16 count;
        TRD_GetRamTrend(buffer, &count);
        for (u16 i = 0; i < count; i++) {
            char line[32];
            snprintf(line, sizeof(line), "TR,%u,%u,%u,%u,%u",
                     buffer[i].hr, buffer[i].spo2, buffer[i].tempX2Minus60,
                     buffer[i].nibpSys, buffer[i].resp);
            USART_TransmitString(line);
            USART_TransmitByte('\r');
            USART_TransmitByte('\n');
        }
    } else {
        /* Unknown command */
        USART_TransmitString("ERR CMD\r\n");
    }
}

/* ===================== Public API ===================== */
void CON_Init(void) {
    USART_Init(UART_BAUD);
    USART_SetRxCallback(CON_OnRxByte);
    RB_Init(&g_rxBuffer, g_rxData, UART_BUFFER_SIZE);
    g_lineIndex = 0;
    g_lineComplete = 0;
}

void CON_SendEvent(const char *event) {
    USART_TransmitString(event);
    USART_TransmitByte('\r');
    USART_TransmitByte('\n');
}

void CON_SendFrame(void) {
    const Vitals_t *v = VIT_GetCurrent();
    u16 mask = ALM_GetActiveMask();
    Priority_t pri = ALM_GetHighestPriority();
    char buf[80];
    snprintf(buf, sizeof(buf),
             "$PM,HR=%u,HV=%u,SP=%u,T=%u,NS=%u,ND=%u,RR=%u,AL=%04X,PRI=%u,ST=%d,SIL=0,UP=%lu*",
             v->hrBpm, v->hrvMs, v->spo2Pct, v->tempCx10,
             v->nibpSys, v->nibpDia, v->respBpm,
             mask, pri, FSM_GetState(), v->monitorSec);
    /* Add checksum (XOR) */
    u8 checksum = 0;
    for (u8 i = 1; buf[i] != '*'; i++) checksum ^= buf[i];
    USART_TransmitString(buf);
    char cs[3];
    snprintf(cs, sizeof(cs), "%02X\r\n", checksum);
    USART_TransmitString(cs);
}

void CON_Parse(void) {
    if (!g_lineComplete) return;
    g_lineComplete = 0;
    process_command((const char*)g_rxLine);
    g_lineIndex = 0;
}

void CON_OnRxByte(u8 data) {
    if (data == '\r' || data == '\n') {
        if (g_lineIndex > 0) {
            g_rxLine[g_lineIndex] = '\0';
            g_lineComplete = 1;
        }
    } else if (g_lineIndex < UART_BUFFER_SIZE - 1) {
        g_rxLine[g_lineIndex++] = data;
    }
}