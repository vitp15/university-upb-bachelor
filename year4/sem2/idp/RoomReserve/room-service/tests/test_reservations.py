import time
import requests

KEYCLOAK_ADMIN_URL = "http://localhost:8082/realms/master/protocol/openid-connect/token"
KEYCLOAK_REALM_TOKEN = "http://localhost:8082/realms/roomreserve/protocol/openid-connect/token"
KC_ADMIN_USER = "admin"
KC_ADMIN_PASS = "admin"

ROOMS_URL = "http://localhost:8080/rooms"
RESERVATIONS_URL = "http://localhost:8080/reservations"


def get_master_admin_token():
    r = requests.post(KEYCLOAK_ADMIN_URL, data={
        'client_id': 'admin-cli',
        'username': KC_ADMIN_USER,
        'password': KC_ADMIN_PASS,
        'grant_type': 'password'
    })
    r.raise_for_status()
    return r.json()['access_token']


def get_realm_token(username, password):
    r = requests.post(KEYCLOAK_REALM_TOKEN, data={
        'client_id': 'roomreserve-postman',
        'username': username,
        'password': password,
        'grant_type': 'password'
    })
    r.raise_for_status()
    return r.json()['access_token']


def create_user(admin_token, username, password):
    payload = {
        'username': username,
        'enabled': True,
        'emailVerified': True,
        'credentials': [{'type': 'password', 'value': password, 'temporary': False}]
    }
    r = requests.post('http://localhost:8082/admin/realms/roomreserve/users', json=payload, headers={'Authorization': f'Bearer {admin_token}'})
    time.sleep(1)
    r2 = requests.get(f'http://localhost:8082/admin/realms/roomreserve/users?username={username}', headers={'Authorization': f'Bearer {admin_token}'})
    r2.raise_for_status()
    users = r2.json()
    if users:
        return users[0]['id']
    return None


def assign_realm_role(admin_token, user_id, role_name='admin'):
    r = requests.get(f'http://localhost:8082/admin/realms/roomreserve/roles/{role_name}', headers={'Authorization': f'Bearer {admin_token}'})
    r.raise_for_status()
    role = r.json()
    r2 = requests.post(f'http://localhost:8082/admin/realms/roomreserve/users/{user_id}/role-mappings/realm', json=[role], headers={'Authorization': f'Bearer {admin_token}'})
    r2.raise_for_status()


def test_reservation_role_enforcement():
    admin_master = get_master_admin_token()

    tmp_user = f'temp_{int(time.time())}'
    tmp_pass = 'pwd12345'
    user_id = create_user(admin_master, tmp_user, tmp_pass)
    assert user_id is not None

    adela_token = get_realm_token('adela', 'adela123')

    room_payload = {
        'name': f'room_{int(time.time())}',
        'capacity': 10,
        'building': 'A',
        'has_projector': False,
        'has_whiteboard': False,
        'is_lab': False
    }
    r = requests.post(ROOMS_URL + '/', json=room_payload, headers={'Authorization': f'Bearer {adela_token}'})
    assert r.status_code == 201
    room = r.json()

    tmp_token = get_realm_token(tmp_user, tmp_pass)
    reservation_payload = {
        'room_id': room['id'],
        'start_time': '2030-01-01T10:00:00Z',
        'end_time': '2030-01-01T11:00:00Z',
        'purpose': 'Test'
    }
    r = requests.post(RESERVATIONS_URL + '/', json=reservation_payload, headers={'Authorization': f'Bearer {tmp_token}'})
    assert r.status_code == 403

    assign_realm_role(admin_master, user_id, 'admin')
    time.sleep(2)

    tmp_token2 = get_realm_token(tmp_user, tmp_pass)
    r = requests.post(RESERVATIONS_URL + '/', json=reservation_payload, headers={'Authorization': f'Bearer {tmp_token2}'})
    assert r.status_code in (200, 201)
