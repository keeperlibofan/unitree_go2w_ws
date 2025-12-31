from setuptools import find_packages, setup

setup(
    name='go2w_twist_bridge_py',
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/go2w_twist_bridge_py']),
        ('share/go2w_twist_bridge_py', ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='nubot',
    maintainer_email='h1105388289@gmail.com',
    description='Go2 twist bridge Python implementation',
    license='Apache License 2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'twist_bridge = go2w_twist_bridge_py.twist_bridge:main',
        ],
    },
)
