import argparse
import cantools
import math

ACCELERATION_MSG_ID = 0x100
ACCELERATION_FSR_MS2 = 2.0 * 9.81

GYRO_MSG_ID = 0x101
GYRO_FSR_RAD_S = 125.0 * (math.pi / 180.0)

DELAY_MSG_ID = 0x102


class MsgGenerator:
    def __init__(self):
        self.signals = []
        self.last_signal_end_bit = 0

    def add_signal(self, length, **signal_args):
        start = self.last_signal_end_bit
        self.last_signal_end_bit += length

        if "conversion" in signal_args:
            if "is_signed" not in signal_args or signal_args["is_signed"] is False:
                if "minimum" not in signal_args:
                    signal_args["minimum"] = signal_args["conversion"].raw_to_scaled(0)
                if "maximum" not in signal_args:
                    signal_args["maximum"] = signal_args["conversion"].raw_to_scaled(
                        2**length - 1
                    )
            else:
                if "minimum" not in signal_args:
                    signal_args["minimum"] = signal_args["conversion"].raw_to_scaled(
                        -(2 ** (length - 1))
                    )
                if "maximum" not in signal_args:
                    signal_args["maximum"] = signal_args["conversion"].raw_to_scaled(
                        2 ** (length - 1) - 1
                    )

        self.signals.append(
            cantools.database.Signal(
                **signal_args,
                length=length,
                start=start,
            )
        )

    def generate_msg(self, **msg_args):
        return cantools.database.Message(
            **msg_args,
            signals=self.signals,
            length=math.ceil(
                self.last_signal_end_bit / 8
            ),  # Convert bit length to byte length
        )


def generate_accelerometer_msg(frame_id):
    bits_in_signal = 16
    scale = ACCELERATION_FSR_MS2 / (2 ** (bits_in_signal - 1) - 1)

    message_generator = MsgGenerator()
    message_generator.add_signal(
        name="Counter",
        length=8,
        is_signed=False,
        unit="unitless",
        comment="Signal counter",
    )
    message_generator.add_signal(
        name="AccelerationX",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="m/s^2",
        comment="Accelerometer X-axis",
    )
    message_generator.add_signal(
        name="AccelerationY",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="m/s^2",
        comment="Accelerometer Y-axis",
    )
    message_generator.add_signal(
        name="AccelerationZ",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="m/s^2",
        comment="Accelerometer Z-axis",
    )

    message = message_generator.generate_msg(
        frame_id=frame_id,
        name="AccelerometerReadout",
        comment="Accelerometer readout",
        senders=["IMU"],
    )

    return message


def generate_gyro_msg(frame_id):
    bits_in_signal = 16
    scale = GYRO_FSR_RAD_S / (2 ** (bits_in_signal - 1) - 1)

    message_generator = MsgGenerator()
    message_generator.add_signal(
        name="Counter",
        length=8,
        is_signed=False,
        unit="unitless",
        comment="Signal counter",
    )
    message_generator.add_signal(
        name="AngularVelocityX",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="rad/s",
        comment="Gyroscope X-axis",
    )
    message_generator.add_signal(
        name="AngularVelocityY",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="rad/s",
        comment="Gyroscope Y-axis",
    )
    message_generator.add_signal(
        name="AngularVelocityZ",
        length=16,
        is_signed=True,
        conversion=cantools.database.conversion.BaseConversion.factory(
            scale=scale, offset=0.0
        ),
        unit="rad/s",
        comment="Gyroscope Z-axis",
    )

    message = message_generator.generate_msg(
        frame_id=frame_id,
        name="GyroscopeReadout",
        comment="Gyroscope readout",
        senders=["IMU"],
    )

    return message


def generate_msg_delay_msg(frame_id):
    conversion = cantools.database.conversion.BaseConversion.factory(
        scale=5, offset=0.0
    )

    message_generator = MsgGenerator()
    message_generator.add_signal(
        name="Counter",
        length=8,
        is_signed=False,
        unit="unitless",
        comment="Signal counter",
    )
    message_generator.add_signal(
        name="AccelAvgDelay",
        length=8,
        is_signed=False,
        unit="microseconds",
        conversion=conversion,
        comment="Average delay between IMU read and the accelerometer CAN message sent",
    )
    message_generator.add_signal(
        name="GyroAvgDelay",
        length=8,
        is_signed=False,
        unit="microseconds",
        conversion=conversion,
        comment="Average delay between IMU read and the gyroscope CAN message sent",
    )

    message = message_generator.generate_msg(
        frame_id=frame_id,
        name="MessageDelayStatistics",
        comment="Statistics about the delay between IMU read and CAN message sent",
        senders=["IMU"],
    )

    return message


def main():
    parser = argparse.ArgumentParser(description="Create a DBC file.")
    parser.add_argument("output", help="Path to save the DBC file")
    args = parser.parse_args()

    db = cantools.database.Database(
        version="0.1",
    )

    db.messages.append(generate_accelerometer_msg(frame_id=ACCELERATION_MSG_ID))
    db.messages.append(generate_gyro_msg(frame_id=GYRO_MSG_ID))
    db.messages.append(generate_msg_delay_msg(frame_id=DELAY_MSG_ID))

    dbc_content = db.as_dbc_string()
    with open(args.output, "w") as f:
        f.write(dbc_content)


if __name__ == "__main__":
    main()
