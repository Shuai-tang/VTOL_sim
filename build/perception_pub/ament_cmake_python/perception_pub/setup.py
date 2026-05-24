from setuptools import find_packages
from setuptools import setup

setup(
    name='perception_pub',
    version='0.0.0',
    packages=find_packages(
        include=('perception_pub', 'perception_pub.*')),
)
