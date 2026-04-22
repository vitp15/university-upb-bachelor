import time
import requests
import threading
import concurrent.futures

KEYCLOAK_ADMIN_URL = "http://127.0.0.1:8082/realms/master/protocol/openid-connect/token"
KEYCLOAK_REALM_TOKEN = "http://127.0.0.1:8082/realms/roomreserve/protocol/openid-connect/token"
KC_ADMIN_USER = "admin"
KC_ADMIN_PASS = "admin"

ROOMS_URL = "http://127.0.0.1:80/api/rooms"
RESERVATIONS_URL = "http://127.0.0.1:80/api/reservations"

def get_master_admin_token():
    r = requests.post(KEYCLOAK_ADMIN_URL, data={
        'client_id': 'admin-cli',
        'username': KC_ADMIN_USER,
        'password': KC_ADMIN_PASS,
        'grant_type': 'password'
    })
    r.raise_for_status()
    return r.json()['access_token']

def create_user(admin_token, username, password):
    payload = {
        'username': username,
        'enabled': True,
        'emailVerified': True,
        'credentials': [{'type': 'password', 'value': password, 'temporary': False}],
        'requiredActions': [] 
    }
    r = requests.post('http://127.0.0.1:8082/admin/realms/roomreserve/users', json=payload, headers={'Authorization': f'Bearer {admin_token}'})
    
    time.sleep(1) 
    r2 = requests.get(f'http://127.0.0.1:8082/admin/realms/roomreserve/users?username={username}', headers={'Authorization': f'Bearer {admin_token}'})
    r2.raise_for_status()
    users = r2.json()
    if users:
        user_data = users[0]
        user_id = user_data['id']
        print(f"DEBUG User Data before update: {user_data}")
        
        user_data['requiredActions'] = []
        user_data['emailVerified'] = True
        user_data['enabled'] = True
        
        r3 = requests.put(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{user_id}', json=user_data, headers={'Authorization': f'Bearer {admin_token}'})
        r3.raise_for_status()
        
      
        r4 = requests.get(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{user_id}', headers={'Authorization': f'Bearer {admin_token}'})
        print(f"DEBUG User Data after update: {r4.json()}")
        
        pwd_payload = {'type': 'password', 'value': password, 'temporary': False}
        r5 = requests.put(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{user_id}/reset-password', json=pwd_payload, headers={'Authorization': f'Bearer {admin_token}'})
        r5.raise_for_status()

        return user_id, password
    return None, None

def assign_realm_role(admin_token, user_id, role_name='admin'):
    r = requests.get(f'http://127.0.0.1:8082/admin/realms/roomreserve/roles/{role_name}', headers={'Authorization': f'Bearer {admin_token}'})
    r.raise_for_status()
    role = r.json()
    r2 = requests.post(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{user_id}/role-mappings/realm', json=[role], headers={'Authorization': f'Bearer {admin_token}'})
    r2.raise_for_status()

def get_realm_token(username, password):
    r = requests.post(KEYCLOAK_REALM_TOKEN, data={
        'client_id': 'roomreserve-postman',
        'username': username,
        'password': password,
        'grant_type': 'password'
    })
    r.raise_for_status()
    return r.json()['access_token']

def test_replication_race_condition():
    print(">>> Starting Replication/Concurrency Test")

    try:
        username = 'adela'
        password = 'adela123'
        
        print(f"Using existing user: {username}")

        try:
             admin_token = get_master_admin_token()
             r = requests.get(f'http://127.0.0.1:8082/admin/realms/roomreserve/users?username={username}', headers={'Authorization': f'Bearer {admin_token}'})
             r.raise_for_status()
             users = r.json()
             if users:
                 u = users[0]
                 print(f"DEBUG Adela state: {u}")
                 u = users[0]
                 print(f"DEBUG Adela state: {u}")
                 
                 u['requiredActions'] = []
                 u['emailVerified'] = True
                 u['enabled'] = True
                 u['firstName'] = 'Adela'
                 u['lastName'] = 'Test'
                 u['email'] = 'adela@example.com'
                 
                 r2 = requests.put(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{u["id"]}', json=u, headers={'Authorization': f'Bearer {admin_token}'})
                 r2.raise_for_status()
                 
                 pwd_payload = {'type': 'password', 'value': password, 'temporary': False}
                 r5 = requests.put(f'http://127.0.0.1:8082/admin/realms/roomreserve/users/{u["id"]}/reset-password', json=pwd_payload, headers={'Authorization': f'Bearer {admin_token}'})
                 r5.raise_for_status()
                 
                 print("Force-fixed Adela account and reset password.")
        except Exception as fix_ex:
             print(f"Warning: could not fix adela account: {fix_ex}")


        token = get_realm_token(username, password)

    except Exception as e:
        print(f"Setup failed: {e}")
        if hasattr(e, 'response') and e.response is not None:
             print(f"Response body: {e.response.text}")
        return

    room_name = f'repl_room_{int(time.time())}'
    room_payload = {
        'name': room_name,
        'capacity': 5,
        'building': 'TestBuilding',
        'has_projector': True,
        'has_whiteboard': True,
        'is_lab': False
    }

    print(f"Creating room: {room_name}")
    resp = requests.post(ROOMS_URL + '/', json=room_payload, headers={'Authorization': f'Bearer {token}'})
    if resp.status_code != 201:
        print(f"Failed to create room: {resp.text}")
        return
    
    room_id = resp.json()['id']
    print(f"Room Created ID: {room_id}")

    reservation_payload = {
        'room_id': room_id,
        'start_time': '2026-06-01T10:00:00',
        'end_time': '2026-06-01T12:00:00',
        'purpose': 'Replication Test'
    }

    threads = 10
    print(f"Launching {threads} concurrent reservation requests...")
    
    success_count = 0
    fail_count = 0
    errors = []

    def make_request(idx):
        try:
            r = requests.post(RESERVATIONS_URL + '/', json=reservation_payload, headers={'Authorization': f'Bearer {token}'})
            return r.status_code, r.text
        except Exception as ex:
            return 999, str(ex)

    with concurrent.futures.ThreadPoolExecutor(max_workers=threads) as executor:
        futures = [executor.submit(make_request, i) for i in range(threads)]
        
        for future in concurrent.futures.as_completed(futures):
            status_code, text = future.result()
            if status_code in (200, 201):
                success_count += 1
            elif status_code in (400, 409):
                fail_count += 1
            else:
                errors.append((status_code, text))

    print("-" * 30)
    print(f"Results: Success={success_count}, Rejected={fail_count}, Errors={len(errors)}")

    if success_count == 1 and fail_count == (threads - 1):
        print(">>> TEST PASSED: Race condition prevented.")
    else:
        print(">>> TEST FAILED: Race condition detected or unexpected errors.")
        if len(errors) > 0:
            print("Errors:", errors)

if __name__ == "__main__":
    test_replication_race_condition()
