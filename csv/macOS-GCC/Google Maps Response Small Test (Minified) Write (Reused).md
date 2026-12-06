
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11208.3 | 1.87524 | 40.201ms | 4390 | 4890 | 239923 | 373.53 | 0.438196 | 1(Win) | true |
| simdjson (reflection) | 9148.97 | 1.56486 | 48.4739ms | 4390 | 4890 | 250753 | 457.607 | 0.107718 | 2(Loss) | true |
| Glaze | 1972.78 | 0.483077 | 234.903ms | 4390 | 1280 | 134529 | 2122.2 | 0.0282646 | 3(Loss) | true |
