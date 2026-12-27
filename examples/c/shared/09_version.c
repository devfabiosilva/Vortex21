#include <stdio.h>
#include <Vortex21.h>

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  uint64_t build_date = w21_build_date(); // Vortex21 build date in uint64_t format
  uint64_t version    = w21_version();    // Vortex21 version in uint64_t format

  //w21_build_date_str(NULL); // prints current build date
  const char *build_date_string = w21_build_date_str(&build_date); // Vortex21 build date in human readable string

  //w21_version_str(NULL); //prints current version
  const char *version_string    = w21_version_str(&version);       // Vortex21 version in human readable string

  fprintf(
    stdout,
    "\nExample: 09- Vortex21 version & build date\n\n"
    "\nVortex build date: %s (%llu)"
    "\nVortex version: %s (%llu)\n\n",
    build_date_string, (unsigned long long)build_date,
    version_string, (unsigned long long)version
  );

  return 0;
}

