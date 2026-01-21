import requests, time

res = requests.post(f"http://127.0.0.1:5000/api/mean_by_category", 
					json={"question": "Percent of adults who report consuming fruit less than one time daily"})
job_id = res.json()['job_id']

time.sleep(0.2)

res = requests.get(f"http://127.0.0.1:5000/api/get_results/{job_id}")

print(res.json())

# res = requests.get(f"http://127.0.0.1:5000/api/graceful_shutdown")
