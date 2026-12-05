#include <w21go.h>
#include <w21_validator.h>
#include <go_w21_errors.h>

int go_get_w21_error(struct soap *soap)
{
  DECLARE_W21_CONFIG
  return config->error;
}

uint64_t go_w21_is_validator_enabled(struct soap *soap)
{
  DECLARE_W21_CONFIG
  return config->in_config & ENABLE_REGEX_VALIDATOR;
}

bool go_w21_has_witsml21(struct soap *soap)
{
  DECLARE_W21_CONFIG
  return config->in_object != NULL;
}

struct hard_stat_t *go_w21_get_stat_phases(struct soap *soap)
{
  DECLARE_W21_CONFIG
  return &config->hardware_statistics;
}

char *go_w21_get_msg(size_t *len, struct soap *soap)
{
  DECLARE_W21_CONFIG
  *len = config->detail_message_len;
  return &config->detail_message[0];
}

char *go_w21_get_xml_msg(size_t *len, struct soap *soap)
{
  DECLARE_W21_CONFIG
  *len = config->detail_message_xml_len;
  return &config->detail_message_xml[0];
}
