#ifndef XSTATUSVX_H		/* prevent circular inclusions */
#define XSTATUSVX_H		/* by using protection macros */

#ifdef __cplusplus
extern "C" {
#endif

#define XST_SUCCESS                     0L
#define XST_FAILURE                     1L

#define XST_INVALID_PARAM               15L	/*!< An invalid parameter was passed*/

#define XST_UART

#define XST_UART_INIT_ERROR         1051L
#define XST_UART_START_ERROR        1052L
#define XST_UART_CONFIG_ERROR       1053L
#define XST_UART_TEST_FAIL          1054L
#define XST_UART_BAUD_ERROR         1055L
#define XST_UART_BAUD_RANGE         1056L


#ifdef __cplusplus
}
#endif

#endif /* end of protection macro */
