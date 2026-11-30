
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1059.38 | 0.113625 | 241.152ms | 2632 | 320 | 2319.36 | 2369.38 | 0.477074 | 2.30355 | 1(Win) | true |
| Jsonifier (two-stage) | 968.365 | 0.402831 | 262.356ms | 2632 | 2560 | 279113 | 2592.07 | 0.0737885 | 2.52686 | 2(Loss) | true |
| Glaze | 799.545 | 0.129725 | 322.475ms | 2632 | 160 | 2653.69 | 3139.38 | 0.0199124 | 3.06108 | 3(Loss) | true |
| simdjson (ondemand) | 731.266 | 0.242123 | 352.478ms | 2632 | 40 | 2762.82 | 3432.5 | 0.411025 | 3.35644 | 4(Loss) | true |
