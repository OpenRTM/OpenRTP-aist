from setuptools import find_packages, setup
import os
from glob import glob

package_name = 'eval8_mobile_base_simulator_py_pkg'

setup(
    name=package_name,
    version='0.0.1',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml', '../LICENSE', '../README.md']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.py')),
        (os.path.join('share', package_name, 'config'), glob('config/*.yaml')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='rsdlab',
    maintainer_email='todo@example.com',
    description='Lifecycle mobile base simulator that integrates velocity commands and publishes odometry and robot path data.',
    license='MIT',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'mobile_base_simulator_node = eval8_mobile_base_simulator_py_pkg.mobile_base_simulator_node:main',
        ],
    },
)
