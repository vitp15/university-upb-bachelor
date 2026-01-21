"""
This module contains the routes for the webserver.
"""

import json
import logging
from flask import request, jsonify
from app import webserver
from app.utils import Task

logger = logging.getLogger('my_logger')

def submit_task(func, request_data):
    """
    Submit a task to ThreadPool
    """
    task: Task = Task(func, request_data.json)
    try:
        return webserver.tasks_runner.submit(task)
    except StopIteration:
        logger.error("Error submitting task, ThreadPool shuted down")
        return jsonify({"status": "error", "reason": "shutting down"})

# Example endpoint definition
@webserver.route('/api/post_endpoint', methods=['POST'])
def post_endpoint():
    """
    Example POST endpoint
    """
    if request.method == 'POST':
        # Assuming the request contains JSON data
        data = request.json

        # Process the received data
        # For demonstration purposes, just echoing back the received data
        response = {"message": "Received data successfully", "data": data}

        # Sending back a JSON response
        return jsonify(response)
    # Method Not Allowed
    return jsonify({"error": "Method not allowed"}), 405

@webserver.route('/api/get_results/<job_id>', methods=['GET'])
def get_response(job_id):
    """
    Get the result of a job
    """
    logger.info("get_result for %s", job_id)
    if int(job_id.split("_")[-1]) in webserver.tasks_runner.done_jobs:
        logger.info("send response from database for %s", job_id)
        return json.load(open(webserver.tasks_runner.database + job_id, "r", encoding="utf8"))
    logger.info("send response running for %s", job_id)
    return jsonify({'status': 'running'})

@webserver.route('/api/jobs', methods=['GET'])
def jobs():
    """
    Get the status of all jobs
    """
    logger.info("jobs")
    jobs_status = []
    for job_id in range(webserver.tasks_runner.job_id):
        if job_id in webserver.tasks_runner.done_jobs:
            jobs_status.append({f"job_id_{job_id}": "done"})
        else:
            jobs_status.append({f"job_id_{job_id}": "running"})
    logger.info("jobs_status: %s", str(jobs_status))
    return jsonify({'status': 'done', 'data': jobs_status})

@webserver.route('/api/num_jobs', methods=['GET'])
def num_jobs():
    """
    Get the number of jobs
    """
    logger.info("num_jobs")
    logger.info("num_jobs: %d",
                webserver.tasks_runner.job_id - len(webserver.tasks_runner.done_jobs))
    return jsonify({'status': 'done',
                    'data': webserver.tasks_runner.job_id
                    - len(webserver.tasks_runner.done_jobs)})

@webserver.route('/api/graceful_shutdown', methods=['GET'])
def graceful_shutdown():
    """
    Graceful shutdown of the webserver
    """
    logger.info("graceful_shutdown")
    logger.info("graceful_shutdown done")
    return jsonify({'status': 'running'}) if webserver.tasks_runner.shutdown() > 0\
                                            else jsonify({'status': 'done'})

@webserver.route('/api/states_mean', methods=['POST'])
def states_mean_request():
    """
    Submit task to calculate the mean of the data for each state
    """
    logger.info("states_mean_request")
    return submit_task(webserver.data_ingestor.states_mean, request)

@webserver.route('/api/state_mean', methods=['POST'])
def state_mean_request():
    """
    Submit task to calculate the mean of the data for a specific state
    """
    logger.info("state_mean_request")
    return submit_task(webserver.data_ingestor.state_mean, request)


@webserver.route('/api/best5', methods=['POST'])
def best5_request():
    """
    Submit task to calculate the best 5 states for a specific question
    """
    logger.info("best5_request")
    return submit_task(webserver.data_ingestor.best5, request)

@webserver.route('/api/worst5', methods=['POST'])
def worst5_request():
    """
    Submit task to calculate the worst 5 states for a specific question
    """
    logger.info("worst5_request")
    return submit_task(webserver.data_ingestor.worst5, request)

@webserver.route('/api/global_mean', methods=['POST'])
def global_mean_request():
    """
    Submit task to calculate the global mean
    """
    logger.info("global_mean_request")
    return submit_task(webserver.data_ingestor.global_mean, request)

@webserver.route('/api/diff_from_mean', methods=['POST'])
def diff_from_mean_request():
    """
    Submit task to calculate the difference from the mean
    """
    logger.info("diff_from_mean_request")
    return submit_task(webserver.data_ingestor.diff_from_mean, request)

@webserver.route('/api/state_diff_from_mean', methods=['POST'])
def state_diff_from_mean_request():
    """
    Submit task to calculate the difference from the mean for a specific state
    """
    logger.info("state_diff_from_mean")
    return submit_task(webserver.data_ingestor.state_diff_from_mean, request)

@webserver.route('/api/mean_by_category', methods=['POST'])
def mean_by_category_request():
    """
    Submit task to calculate the mean of the data for each category
    """
    logger.info("mean_by_category")
    return submit_task(webserver.data_ingestor.mean_by_category, request)

@webserver.route('/api/state_mean_by_category', methods=['POST'])
def state_mean_by_category_request():
    """
    Submit task to calculate the mean of the data for each category for a specific state
    """
    logger.info("state_mean_by_category")
    return submit_task(webserver.data_ingestor.state_mean_by_category, request)

# You can check localhost in your browser to see what this displays
@webserver.route('/')
@webserver.route('/index')
def index():
    """
    Display the available routes
    """
    routes = get_defined_routes()
    msg = "Hello, World!\n Interact with the webserver using one of the defined routes:\n"

    # Display each route as a separate HTML <p> tag
    paragraphs = "".join([f"<p>{route}</p>" for route in routes])

    msg += paragraphs
    return msg

def get_defined_routes():
    """
    Get the defined routes
    """
    routes = []
    for rule in webserver.url_map.iter_rules():
        methods = ', '.join(rule.methods)
        routes.append(f"Endpoint: \"{rule}\" Methods: \"{methods}\"")
    return routes
