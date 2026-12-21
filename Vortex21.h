#ifndef VORTEX21_H
 #define VORTEX21_H

#include <w21_config.h>
#include <cws_utils.h>
#include <w21_input.h>
#include <w21_deserializer.h>
#include <w21_errors.h>

#define _W21_CONFIG_PTR(x)    ((W21_CONFIG *)(x->user))
#define W21_ERROR(x)          _W21_CONFIG_PTR(x)->error
#define W21_DETAIL_MSG(x)     _W21_CONFIG_PTR(x)->detail_message
#define W21_XML_DETAIL_MSG(x) _W21_CONFIG_PTR(x)->detail_message_xml

#endif

