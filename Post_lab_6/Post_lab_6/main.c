/*
 * Post_lab_6.c
 *
 * Created: 24/04/2026 09:28:14 a. m.
 * Author : Christian
 */ 
/****************************************/
// Encabezado (Libraries)
#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include <util/delay.h>
#include "Librerias/UART.h"
#include "Librerias/ASCII.h"
#include "Librerias/ADC.h"

#include <avr/pgmspace.h>

const char ascii_art[] PROGMEM =
"Mambo!\n"
"   .-=.\n"
"   .*=*+.\n"
"... etc ...\n";

#define BAUD 9600
#define UBRR ((F_CPU/16/BAUD)-1)
volatile uint8_t opcion = 0;
volatile uint8_t dato_rx = 0;
/****************************************/
// Function prototypes
void UART_writeString_P(const char *progmem_s);
void mostrar_menu(void);
/****************************************/
// Main Function
int	main(void)
{
	initADC();
	initUART(UBRR);
	initASCII();
	UART_writeString_P(PSTR("Mambo! \n"));
	sei();
	while (1)
	{
		mostrar_menu();
		while (dato_rx == 0);
		opcion = dato_rx;
		dato_rx = 0;
		switch(opcion)
		{
			case '1':
			{
				UART_writeString("\n\rLeyendo ADC (presiona 0 para salir)\n\r");
				while (1)
				{
					uint16_t valor = readADC(0);
					// Espacio para el texto
					char buffer[10];
					// Convertir el valor a texto
					itoa(valor, buffer, 10);
					// Imprimir texto
					UART_writeString("Valor: ");
					UART_writeString(buffer);
					UART_writeString("\n\r");
					// Esperar para que se pueda leer correctamente
					_delay_ms(700);
					// Salir si presiona '0'
					if(dato_rx == '0')
					{
						dato_rx = 0;
						break;
					}
				}
			}
			break;
			
			case '2':
			{
				UART_writeString("\n\rModo ASCII (presiona 0 para salir)\n\r");
				while (1)
				{
					if(dato_rx != 0)
					{
						if(dato_rx == '0')
						{
							dato_rx = 0;
							break;
						}

						// Mostrar en los LEDs
						write_ASCII(dato_rx);

						// Mostrar en la terminal
						UART_writeString("\n\rRecibido: ");
						UART_writeChar(dato_rx);
						UART_writeString("\n\r");

						dato_rx = 0;
					}
				}
			}
			break;
			case '3':
			{
				UART_writeString_P(PSTR("                    .-=.\n"));
				UART_writeString_P(PSTR("                    .*=*+.        .:-====++++++===--:..                     ..\n"));
				UART_writeString_P(PSTR("                    .#+==*= .-%%#+====================*%*.                .+**:\n"));
				UART_writeString_P(PSTR("                   +###===*#+============================+*-.          .-**=*+=\n"));
				UART_writeString_P(PSTR("             ..  ...@%#==*%+**+==================+==========*.     ..-%*==+*-#:\n"));
				UART_writeString_P(PSTR("                   .=@%%*++*...-**=========+*####%**=======#-    .+*+===**-:=#.\n"));
				UART_writeString_P(PSTR("          .+#####*-*+====+*     .#===+*##=:.    =%+#%#****%+...-#+====**::::#:\n"));
				UART_writeString_P(PSTR("          =*+++++*#+=====**=:...**%+-..        .%============*#=====+#:::::++\n"));
				UART_writeString_P(PSTR("          :**++**#+==========*#+:.        ...:-*=============*=====++:::::=*.\n"));
				UART_writeString_P(PSTR("          ..#*++#*========*%-..       .-*#+===================+====*:::::=#.\n"));
				UART_writeString_P(PSTR("             #**@======+*=.      .-+**+==============================-:-*=.\n"));
				UART_writeString_P(PSTR("            .%+*%==+%+=.      .-*=====+#=============================*%+**.\n"));
				UART_writeString_P(PSTR("         -: =#++*###-..   .=**======*#=============*======================*-.\n"));
				UART_writeString_P(PSTR("          -#-#***#=*...-#%*=====+#%+=============*#========================*+.\n"));
				UART_writeString_P(PSTR("           .=#*##*+#%#*+***###%#==============+#=..**===+#+=================+#.\n"));
				UART_writeString_P(PSTR("             ..+*=::....:-+%%*=============*#=.     .+*%*#+=*+===============+*.\n"));
				UART_writeString_P(PSTR("                 .*+======+#==========*##=:..  .-=-. .#%**###=================*=.\n"));
				UART_writeString_P(PSTR("                -*=======**===++****=.       .:..  .=+:. :+=#+=================*.\n"));
				UART_writeString_P(PSTR("              .++========*-*#-.-+:                   .-#.   ++=================+.\n"));
				UART_writeString_P(PSTR("             .=*=========+=.                  .++=..   .==. -*==================:.\n"));
				UART_writeString_P(PSTR("             .*=========*- ..=:..            .+-::::.   .-=.-*==================++.\n"));
				UART_writeString_P(PSTR("             *+========*-  :+::-=.           :*::::-*.....-*-*===================+=.\n"));
				UART_writeString_P(PSTR("            .*========+*...#:::-+:           :*:::::#......=**====================*:\n"));
				UART_writeString_P(PSTR("           .*=========#....%:::-+.           .+-::::%.......#+==========*=========+=\n"));
				UART_writeString_P(PSTR("          .++=========*....==.:*:.            :+:..==.......#+=========+*==========#\n"));
				UART_writeString_P(PSTR("          -*==========*.....:=-...             .:++:.......+*==========+*==========#.\n"));
				UART_writeString_P(PSTR("          *+==========*-........-:=====+*+=-::-++:........=#=++========*+==========#-\n"));
				UART_writeString_P(PSTR("         .#===========#@.......#:::::::::::::::::=-......=@+...#=======#+==========*=\n"));
				UART_writeString_P(PSTR("         =*===++====*=.........#:::::::::::::::::*:............#======+#========#==*=\n"));
				UART_writeString_P(PSTR("         *+====#====+=.........-+::::::::::::::+*.............-*======%=======++#==#-\n"));
				UART_writeString_P(PSTR("         *+=====%====+=..........=+*+:-+==+**=-.. ......:+*+==%======%=======++=*==#.\n"));
				UART_writeString_P(PSTR("        .**======#+====**:......                    .-**=====*+====##======**.=*==*=\n"));
				UART_writeString_P(PSTR("       .#*#+=======#*===**+#=..                    :#=======**===#*===+*#%%##+===*+.\n"));
				UART_writeString_P(PSTR("      :**+*#=========+#**#+===+*+--...           .-*=======#*+*#*===+=========+**:\n"));
				UART_writeString_P(PSTR("     .%*+++**#=====================+*-+#=      :*+*=======++======++..:=+**+=:...\n"));
				UART_writeString_P(PSTR("    :%*++++*%.:*#####+===++=========+*.+=        .-===**+==========+-\n"));
				UART_writeString_P(PSTR("   :**+++++#:.#*++++#-  ..-=+%+======% -==*#%%%#-=+*=+=============+=\n"));
				UART_writeString_P(PSTR("  .**+++++*+.**++++*#..=*======**===++ .+-.::::=+.  .=*#**#+=======**=.\n"));
				UART_writeString_P(PSTR(" .+#+++++**:-#+++++#-.*=========++=++.  .%:::-*:.   .+*++*+:#=====#+::#:.\n"));
				UART_writeString_P(PSTR(" =#++++++#-.#*++++*#.++===========*+.    :*:*=.    :=#+++*-:++==*+:::::+=.\n"));
				UART_writeString_P(PSTR(":#*#**#**#.=*+++++#+:#====++*###%+#+*******%#+++=---%+++*+::::-:::::::::=+.\n"));
				UART_writeString_P(PSTR("...   .*+.:**++++*#::#==#=*-:::**%#######*###%######%#++#::::::::::::::::#:\n"));
				UART_writeString_P(PSTR("          -#*++++**..=+#:-+:::=#+%#######%###%*######%+++:::::::::::::::=*\n"));
				UART_writeString_P(PSTR("          **+**++*+. ....-+:::#++*#%###%%....:%%##%@@*++#+:::::::::::::==.\n"));
				UART_writeString_P(PSTR("         .%#=.:***=.      -*-:#+++%%%%##+    .=##%%%*+++++*#=:::::::::+-.\n"));
				UART_writeString_P(PSTR("         :+.    .*=        .:###+++@%%%#-     .##%%%#++++++*#+=+**+-::#.\n"));
				UART_writeString_P(PSTR("                            .-==#++++#.        .:-#++++++++#===+++*+++*.\n"));
				UART_writeString_P(PSTR("                            .+..+*+++*+          +*++++++++#-+:      :*\n"));
			}
			break;
			default:
			{
				UART_writeString("\n\rOpción no válida\n\r");
			}
			break;
		}
	}
}
/****************************************/
// NON-Interrupt subroutines
void UART_writeString_P(const char *progmem_s)
{
	char c;
	while ((c = pgm_read_byte(progmem_s++)))
	{
		UART_writeChar(c);
	}
}
void mostrar_menu(void)
{
	UART_writeString_P(PSTR("\n\r--- MENU ---\n\r"));
	UART_writeString_P(PSTR("1) Leer Potenciometro\n\r"));
	UART_writeString_P(PSTR("2) Enviar ASCII\n\r"));
	UART_writeString_P(PSTR("3) Mambo!\n\r"));
	UART_writeString_P(PSTR("Seleccione una opcion: "));
}
/****************************************/
// Interrupt routines
ISR(USART_RX_vect)
{
	uint8_t data = UDR0;
	//UART_writeChar(data);
	dato_rx = data;
	write_ASCII(data);
}