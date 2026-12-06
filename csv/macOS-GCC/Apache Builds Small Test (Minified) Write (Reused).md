
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11042.4 | 2.64457 | 25.079ms | 2632 | 4890 | 176710 | 227.311 | 2.99558 | 1(Win) | true |
| simdjson (reflection) | 7926.31 | 2.13583 | 33.954ms | 2632 | 4890 | 223703 | 316.676 | 0.627793 | 2(Loss) | true |
| Glaze | 3431.4 | 1.24321 | 75.744ms | 2632 | 2560 | 211717 | 731.5 | 0.232941 | 3(Loss) | true |
