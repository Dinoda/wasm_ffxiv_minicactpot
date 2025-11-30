const MAX_INT = 2147483647;
const display = {
	row1: document.getElementById("game_row1"),
	row2: document.getElementById("game_row2"),
	row3: document.getElementById("game_row3"),
	col1: document.getElementById("game_col1"),
	col2: document.getElementById("game_col2"),
	col3: document.getElementById("game_col3"),
	diag_left: document.getElementById("game_diag_left"),
	diag_right: document.getElementById("game_diag_right"),
};

const form = document.getElementById('game_form');

const inputs = form.querySelectorAll('input');

class Pointer {
	constructor(heap, type) {
		this.heap = heap;
		this.type = type;
		this.size = 0;
		this.ptr = null;
	}

	alloc(size) {
		this.size = size;
		this.ptr = Module._malloc(
			this.type.BYTES_PER_ELEMENT * this.size
		);
	}

	set(array) {
		if (! (array instanceof this.type)) {
			array = this.type.from(array);
		}

		this.heap.set(array, this.ptr / array.BYTES_PER_ELEMENT);
	}

	getWhole() {
		const pointer = this.ptr / this.type.BYTES_PER_ELEMENT;

		return this.heap.subarray(
			pointer,
			pointer + this.size
		);
	}
}

document.getElementById('myButton').addEventListener('click', () => {
	alert('Check console');

	const array = [1, 0, 0, 2, 0, 0, 3, 0, 0];

	const pointer = new Pointer(HEAPU32, Uint32Array);
	const resultPointer = new Pointer(HEAPU32, Uint32Array);

	pointer.alloc(array.length);
	pointer.set(array);

	resultPointer.alloc(8);

	const result = Module.ccall(
		'myFunction',
		null,
		['number', 'number', 'number'],
		[pointer.ptr, array.length, resultPointer.ptr]
	);

	const resultArray = resultPointer.getWhole();

	console.log(resultArray);

});



