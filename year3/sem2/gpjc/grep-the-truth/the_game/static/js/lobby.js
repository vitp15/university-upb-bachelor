document.addEventListener("DOMContentLoaded", () => {
	const configDiv = document.getElementById("ws-config");
	if (!configDiv) return;

	const gameTypeId = configDiv.dataset.gametypeId;
	const totalPlayers = configDiv.dataset.totalPlayers;
	const cnt = document.getElementById("playerCount");

	const protocol = location.protocol === "https:" ? "wss" : "ws";
	const socketUrl = `${protocol}://${location.host}/ws/lobby/${gameTypeId}/`;
	const sock = new WebSocket(socketUrl);

	sock.onmessage = e => {
		const msg = JSON.parse(e.data);

		if (msg.action === "waiting") {
			cnt.innerText = `${msg.count} / ${totalPlayers}`;
		} else if (msg.action === "start") {
			window.location.href = msg.url;
		}
	};

	sock.onclose = () => {
		cnt.innerText = "Conexiune închisă";
		window.location.href = "/";
	};
});
