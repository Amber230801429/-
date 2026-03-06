#include "oled.h"
#include "OLED_Font.h"



void OLED_I2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = OLED_SCL | OLED_SDA;
 	GPIO_Init(OLED_PROT, &GPIO_InitStructure);
	
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}


void OLED_I2C_Start(void)
{
	OLED_W_SDA(1);
	OLED_W_SCL(1);
	OLED_W_SDA(0);
	OLED_W_SCL(0);
}


void OLED_I2C_Stop(void)
{
	OLED_W_SDA(0);
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}


void OLED_I2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i++)
	{
		OLED_W_SDA(Byte & (0x80 >> i));
		OLED_W_SCL(1);
		OLED_W_SCL(0);
	}
	OLED_W_SCL(1);	
	OLED_W_SCL(0);
}


void OLED_WriteCommand(uint8_t Command)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		
	OLED_I2C_SendByte(0x00);		
	OLED_I2C_SendByte(Command); 
	OLED_I2C_Stop();
}


void OLED_WriteData(uint8_t Data)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		
	OLED_I2C_SendByte(0x40);		
	OLED_I2C_SendByte(Data);
	OLED_I2C_Stop();
}


void OLED_SetCursor(uint8_t Y, uint8_t X)
{
	OLED_WriteCommand(0xB0 | Y);					
	OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));	
	OLED_WriteCommand(0x00 | (X & 0x0F));			
}


void OLED_Clear(void)
{  
	uint8_t i, j;
	for (j = 0; j < 8; j++)
	{
		OLED_SetCursor(j, 0);
		for(i = 0; i < 128; i++)
		{
			OLED_WriteData(0x00);
		}
	}
}


void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{      	
	uint8_t i;
	OLED_SetCursor((Line - 1) * 2, (Column - 1) * 8);		
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i]);			
	}
	OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);	
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);		
	}
}


void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i++)
	{
		OLED_ShowChar(Line, Column + i, String[i]);
	}
}





uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}


void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}


void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
	uint8_t i;
	uint32_t Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(Line, Column, '+');
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(Line, Column, '-');
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i + 1, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}


void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)							
	{
		SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
		if (SingleNumber < 10)
		{
			OLED_ShowChar(Line, Column + i, SingleNumber + '0');
		}
		else
		{
			OLED_ShowChar(Line, Column + i, SingleNumber - 10 + 'A');
		}
	}
}


void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(2, Length - i - 1) % 2 + '0');
	}
}


void OLED_ShowChinese(uint8_t Line, uint8_t Column, char *ChineseString)
{
    uint8_t i = 0;         
    uint8_t current_col = Column;
    char single_char_gbk[2]; 
    uint16_t hz_idx_byte_pos; 
    uint8_t found_char_index; 

    while (ChineseString[i] != '\0' && ChineseString[i+1] != '\0') 
    {
        single_char_gbk[0] = ChineseString[i];
        single_char_gbk[1] = ChineseString[i+1];
        i += 2; 

        
        found_char_index = 0xFF; 
        for (hz_idx_byte_pos = 0; hz_index[hz_idx_byte_pos] != '\0' && hz_index[hz_idx_byte_pos+1] != '\0'; hz_idx_byte_pos += 2)
        {
            if (hz_index[hz_idx_byte_pos] == single_char_gbk[0] && hz_index[hz_idx_byte_pos+1] == single_char_gbk[1])
            {
                found_char_index = hz_idx_byte_pos / 2; 
                break;
            }
        }

        if (found_char_index != 0xFF) 
        {
            uint8_t k;
            uint16_t char_data_offset = found_char_index * 32; 

            OLED_SetCursor((Line - 1) * 2, (current_col - 1) * 16);      
            for (k = 0; k < 16; k++)
            {
                OLED_WriteData(hz[char_data_offset + k]);                 
            }
            OLED_SetCursor((Line - 1) * 2 + 1, (current_col - 1) * 16);  
            for (k = 0; k < 16; k++)
            {
                OLED_WriteData(hz[char_data_offset + k + 16]);            
            }
            current_col++; 
            if (current_col > 8) 
            {
                
                break; 
            }
        }
        
	}
}


static void OLED_ShowCharAtPixel(uint8_t Line, uint8_t PixelX, char Char)
{
	uint8_t i;
	OLED_SetCursor((Line - 1) * 2, PixelX);		
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i]);	
	}
	OLED_SetCursor((Line - 1) * 2 + 1, PixelX);	
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);	
	}
}


static void OLED_ShowSingleChineseAtPixel(uint8_t Line, uint8_t PixelX, char *GBKBytes)
{
	uint16_t hz_idx_byte_pos;
	uint8_t found_char_index = 0xFF;	
	
	
	for (hz_idx_byte_pos = 0; hz_index[hz_idx_byte_pos] != '\0' && hz_index[hz_idx_byte_pos+1] != '\0'; hz_idx_byte_pos += 2)
	{
		if (hz_index[hz_idx_byte_pos] == GBKBytes[0] && hz_index[hz_idx_byte_pos+1] == GBKBytes[1])
		{
			found_char_index = hz_idx_byte_pos / 2;	
			break;
		}
	}
	
	if (found_char_index != 0xFF)	
	{
		uint8_t k;
		uint16_t char_data_offset = found_char_index * 32;	
		
		OLED_SetCursor((Line - 1) * 2, PixelX);		
		for (k = 0; k < 16; k++)
		{
			OLED_WriteData(hz[char_data_offset + k]);	
		}
		OLED_SetCursor((Line - 1) * 2 + 1, PixelX);	
		for (k = 0; k < 16; k++)
		{
			OLED_WriteData(hz[char_data_offset + k + 16]);	
		}
	}
}


uint8_t OLED_GetMixedStringPixelWidth(char *MixedString)
{
	uint8_t pixel_width = 0;
	uint16_t i = 0;
	
	while (MixedString[i] != '\0')
	{
		if ((uint8_t)MixedString[i] < 0x80)	
		{
			pixel_width += 8;
			i++;
		}
		else	
		{
			if (MixedString[i+1] != '\0')	
			{
				pixel_width += 16;
				i += 2;
			}
			else
			{
				break;	
			}
		}
	}
	
	return pixel_width;
}


uint8_t OLED_ShowMixedString(uint8_t Line, uint8_t PixelX, char *MixedString)
{
	uint8_t current_pixel_x = PixelX;
	uint16_t i = 0;
	char gbk_bytes[2];
	
	while (MixedString[i] != '\0')
	{
		
		if (current_pixel_x >= 128)
		{
			break;	
		}
		
		if ((uint8_t)MixedString[i] < 0x80)	
		{
			OLED_ShowCharAtPixel(Line, current_pixel_x, MixedString[i]);
			current_pixel_x += 8;	
			i++;
		}
		else	
		{
			if (MixedString[i+1] != '\0')	
			{
				
				if (current_pixel_x + 16 > 128)
				{
					break;	
				}
				
				gbk_bytes[0] = MixedString[i];
				gbk_bytes[1] = MixedString[i+1];
				OLED_ShowSingleChineseAtPixel(Line, current_pixel_x, gbk_bytes);
				current_pixel_x += 16;	
				i += 2;
			}
			else
			{
				break;	
			}
		}
	}
	
	return current_pixel_x;	
}


void OLED_Init(void)
{
	uint32_t i, j;
	
	for (i = 0; i < 1000; i++)			
	{
		for (j = 0; j < 1000; j++);
	}
	
	OLED_I2C_Init();			
	
	OLED_WriteCommand(0xAE);	
	
	OLED_WriteCommand(0xD5);	
	OLED_WriteCommand(0x80);
	
	OLED_WriteCommand(0xA8);	
	OLED_WriteCommand(0x3F);
	
	OLED_WriteCommand(0xD3);	
	OLED_WriteCommand(0x00);
	
	OLED_WriteCommand(0x40);	
	
	OLED_WriteCommand(0xA1);	
	
	OLED_WriteCommand(0xC8);	

	OLED_WriteCommand(0xDA);	
	OLED_WriteCommand(0x12);
	
	OLED_WriteCommand(0x81);	
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9);	
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB);	
	OLED_WriteCommand(0x30);

	OLED_WriteCommand(0xA4);	

	OLED_WriteCommand(0xA6);	

	OLED_WriteCommand(0x8D);	
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xAF);	
		
	OLED_Clear();				
}
