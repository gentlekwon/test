
/*-------------------------------------------------------------------------------
				             SELECT PLATFORM
-------------------------------------------------------------------------------*/
// Software Version
#define TEST_CODE		( 1 )

#if TEST_CODE
	#define SW_VERSION	"TEST"
#else
	#define SW_VERSION	"0.1"
#endif


// Channel Configuration
#define NUM_OF_CH			( 1 )	// Number of accelerometer channel (SPI1 only)

// Etc.
#define ACC_BUF_DEPTH		( 256 )
#define DATA_BUF_DEPTH		( 1000 )
#define OV_TEMP_LMT			( 100 ) // STM32G431KBU3 Junction Temperature : 125[deg]
