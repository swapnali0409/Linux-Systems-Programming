#include <stdio.h>
#include <string.h>

int read_sensor(int *sensor)
{
    return *sensor;
}

void process_sensor(int *sensor)
{
    int value = read_sensor(sensor);

    printf("Sensor value: %d\n", value);
}

int main(int argc, char *argv[])
{
    int temperature = 25;

    int *sensor = &temperature;

    if (argc == 2 &&
        strcmp(argv[1], "crash") == 0)
    {
        sensor = NULL;
    }

    process_sensor(sensor);

    return 0;
}
