/*
 * usbio.h
 *
 *  Created on: Jun 30, 2026
 *      Author: e.maksimov
 */

#ifndef APP_USBIO_H_
#define APP_USBIO_H_

#include <cstdint>

namespace maxssau
{

#include "comio_config.h"

#pragma pack(push, 1)

typedef struct
{
	uint32_t	parse_error;
	uint32_t	invalid_content;
	uint32_t	invalid_exec_function;
} COMIO_ERROR_COUNTER;

typedef struct
{
	uint32_t			magic;
	uint32_t			command;
	uint32_t			sub_command;
	uint32_t			data_size;

} COMIO_COMMAND;

typedef struct
{
	COMIO_COMMAND	command;
	uint8_t			data[COMIO_BUFFER_SIZE-sizeof(command)];
} COMIO_COMMAND_DATA;

typedef union
{
	COMIO_COMMAND_DATA		header;
	uint8_t					buffer[COMIO_BUFFER_SIZE];
} COMIO_BUFFER;

#pragma pack(pop)

class COMIO
{
public:

	bool (* ExecuteMessage)(uint8_t* data, COMIO_COMMAND command);
	bool (* Transmit_Function)(uint8_t* data, unsigned int length);


	const uint32_t	max_block_size=COMIO_BUFFER_SIZE-sizeof(COMIO_COMMAND);

	enum
	{
		COMIO_CONFIG
		,COMIO_BLOCK_READ
		,COMIO_BLOCK_WRITE

	} COMMANDS;

	COMIO()
	{

	};
	~COMIO()
	{

	}

	bool SendPack(COMIO_COMMAND command, uint8_t* input_buffer, unsigned int input_length)
	{
		bool result=false;

		if(input_length<=(COMIO_BUFFER_SIZE-sizeof(COMIO_COMMAND)))
		{

			buffer_tx.header.command.command=command.command;
			buffer_tx.header.command.data_size=input_length;
			buffer_tx.header.command.magic=COMIO_MAGIC;
			buffer_tx.header.command.sub_command=command.sub_command;

			for(size_t i=0;i<input_length;i++)
			{
				buffer_tx.header.data[i]=input_buffer[i];
			}
			if(Transmit_Function!=nullptr)
			{
				result=Transmit_Function(buffer_tx.buffer,input_length+sizeof(COMIO_COMMAND));
			}
			else
			{

			}

		}

		return result;
	}

	bool ParsePack(uint8_t* input_buffer, unsigned int input_length)
	{
		bool result=false;
		busy=true;

		if(input_length<sizeof(COMIO_COMMAND))
		{
			/*	invalid block: size less command struct
			 *
			 */
			errors_counter.parse_error++;
			result=false;
		}
		else
		{
			// copy bytes to buffer
			for(size_t i=0;i<input_length;i++)
			{
				buffer_rx.buffer[i]=input_buffer[i];
			}

			if(buffer_rx.header.command.magic==COMIO_MAGIC)
			{
				// good magic number, check data size
				if((buffer_rx.header.command.data_size+sizeof(COMIO_COMMAND))==input_length)
				{
					if(ExecuteMessage!=nullptr)
					{
						if(ExecuteMessage(buffer_rx.header.data,buffer_rx.header.command))
						{
							result=true;
						}
						else
						{
							errors_counter.invalid_exec_function++;
						}
					}
				}
			}
			else
			{
				errors_counter.invalid_content++;
			}
		}
		busy=false;
		return result;
	}

	bool GetStatus()
	{
		return busy;
	}

private:
	COMIO_BUFFER			buffer_rx;
	COMIO_BUFFER			buffer_tx;
	COMIO_ERROR_COUNTER		errors_counter;

	bool					busy;
};


}
#endif /* APP_USBIO_H_ */
