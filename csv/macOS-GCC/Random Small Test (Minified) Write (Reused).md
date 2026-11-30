
----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11287.6 | 1.91964 | 47.1501ms | 5094 | 4890 | 333779 | 430.384 | 0.299147 | 1(Win) | true |
| simdjson (reflection) | 8560.49 | 1.28471 | 62.5669ms | 5094 | 4890 | 259922 | 567.493 | 2.19572 | 2(Loss) | true |
| Glaze | 2067.95 | 0.83915 | 232.095ms | 5094 | 640 | 248714 | 2349.2 | 0.726842 | 3(Loss) | true |
