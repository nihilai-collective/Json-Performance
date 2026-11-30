
----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (generic) DID NOT CONVERGE | 1454.25 | 0.834882 | 5035.26ms | 4219120 | 30 | 1.60081e+10 | 2.76684e+06 | 5.32366 | -(Win) | false |
| simdjson (ondemand) DID NOT CONVERGE | 1210.98 | 1.20656 | 5524.45ms | 4219120 | 80 | 1.28575e+11 | 3.32266e+06 | 5.23445 | -(Loss) | false |
