"""
__init__ for flask
"""

import os
import time
import logging
from logging.handlers import RotatingFileHandler
from flask import Flask
from app.data_ingestor import DataIngestor
from app.task_runner import ThreadPool
from app.utils import MyBarrier

# set up logging
logger = logging.getLogger('my_logger')
handler = RotatingFileHandler("webserver.log", maxBytes=102400, backupCount=10)
formatter = logging.Formatter(fmt="%(asctime)s - %(levelname)s - %(message)s",
                            datefmt="%Y-%m-%d %H:%M:%S")
formatter.converter = time.gmtime
handler.setFormatter(formatter)
logger.setLevel(logging.DEBUG)
logger.addHandler(handler)

logger.info("Server started")

if not os.path.exists('results'):
    os.mkdir('results')

webserver = Flask(__name__)
my_barrier = MyBarrier()
webserver.tasks_runner = ThreadPool(my_barrier)

webserver.tasks_runner.start()

webserver.data_ingestor = DataIngestor("./nutrition_activity_obesity_usa_subset.csv", my_barrier)

webserver.job_counter = 1

from app import routes
