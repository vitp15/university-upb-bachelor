document.addEventListener('DOMContentLoaded', function () {
	const dropdownSelected = document.getElementById('dropdown-selected');
	const dropdownList = document.getElementById('dropdown-list');
	const selectedText = document.getElementById('selected-text');
	const options = document.querySelectorAll('.dropdown-option');
	const gametypeInput = document.getElementById("gametype-input");

	dropdownSelected.addEventListener('click', function (e) {
		dropdownList.classList.toggle('hidden');
		e.stopPropagation();
	});

	options.forEach(option => {
		option.addEventListener('click', function () {
			selectedText.textContent = option.textContent;
            gametypeInput.value = option.dataset.id;
            dropdownList.classList.add("hidden");
		});
	});

	// Close dropdown if clicked outside
	document.addEventListener('click', function () {
		dropdownList.classList.add('hidden');
	});
});

document.addEventListener("DOMContentLoaded", function () {
	const toggleBtn = document.getElementById("menu-toggle");
	const dropdown = document.getElementById("dropdown-menu");

	toggleBtn.addEventListener("click", function (e) {
		dropdown.classList.toggle("hidden");
		e.stopPropagation();
	});

	document.addEventListener("click", function () {
		dropdown.classList.add("hidden");
	});
});
