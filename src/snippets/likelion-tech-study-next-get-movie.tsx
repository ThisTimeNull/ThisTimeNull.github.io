export async function getMovie(id: string) {
	// console.log(`Fetching movies: ${Date.now()}`);
	// await new Promise((resolve) => setTimeout(resolve, 5000));
	const response = await fetch(`${API_URL}/${id}`);
	return response.json();
}
