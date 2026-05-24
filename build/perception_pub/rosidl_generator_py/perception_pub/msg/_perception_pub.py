# generated from rosidl_generator_py/resource/_idl.py.em
# with input from perception_pub:msg/PerceptionPub.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_PerceptionPub(type):
    """Metaclass of message 'PerceptionPub'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('perception_pub')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'perception_pub.msg.PerceptionPub')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__perception_pub
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__perception_pub
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__perception_pub
            cls._TYPE_SUPPORT = module.type_support_msg__msg__perception_pub
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__perception_pub

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class PerceptionPub(metaclass=Metaclass_PerceptionPub):
    """Message class 'PerceptionPub'."""

    __slots__ = [
        '_header',
        '_distance',
        '_angle_normal',
        '_angle_tangential',
        '_angular_velocity_normal',
        '_angular_velocity_tangential',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'distance': 'double',
        'angle_normal': 'double',
        'angle_tangential': 'double',
        'angular_velocity_normal': 'double',
        'angular_velocity_tangential': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.distance = kwargs.get('distance', float())
        self.angle_normal = kwargs.get('angle_normal', float())
        self.angle_tangential = kwargs.get('angle_tangential', float())
        self.angular_velocity_normal = kwargs.get('angular_velocity_normal', float())
        self.angular_velocity_tangential = kwargs.get('angular_velocity_tangential', float())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.header != other.header:
            return False
        if self.distance != other.distance:
            return False
        if self.angle_normal != other.angle_normal:
            return False
        if self.angle_tangential != other.angle_tangential:
            return False
        if self.angular_velocity_normal != other.angular_velocity_normal:
            return False
        if self.angular_velocity_tangential != other.angular_velocity_tangential:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def distance(self):
        """Message field 'distance'."""
        return self._distance

    @distance.setter
    def distance(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'distance' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'distance' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._distance = value

    @builtins.property
    def angle_normal(self):
        """Message field 'angle_normal'."""
        return self._angle_normal

    @angle_normal.setter
    def angle_normal(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angle_normal' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'angle_normal' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._angle_normal = value

    @builtins.property
    def angle_tangential(self):
        """Message field 'angle_tangential'."""
        return self._angle_tangential

    @angle_tangential.setter
    def angle_tangential(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angle_tangential' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'angle_tangential' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._angle_tangential = value

    @builtins.property
    def angular_velocity_normal(self):
        """Message field 'angular_velocity_normal'."""
        return self._angular_velocity_normal

    @angular_velocity_normal.setter
    def angular_velocity_normal(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angular_velocity_normal' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'angular_velocity_normal' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._angular_velocity_normal = value

    @builtins.property
    def angular_velocity_tangential(self):
        """Message field 'angular_velocity_tangential'."""
        return self._angular_velocity_tangential

    @angular_velocity_tangential.setter
    def angular_velocity_tangential(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angular_velocity_tangential' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'angular_velocity_tangential' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._angular_velocity_tangential = value
