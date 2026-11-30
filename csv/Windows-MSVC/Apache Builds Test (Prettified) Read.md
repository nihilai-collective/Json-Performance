
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1172.85 | 0.313484 | 5194.38ms | 124597 | 1280 | 1.29113e+08 | 101313 | 0.0705852 | 2.59076 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1037.95 | 0.212573 | 5847.91ms | 124597 | 2560 | 1.51606e+08 | 114480 | 0.119589 | 2.92765 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1035.75 | 0.180244 | 5857.97ms | 124597 | 2560 | 1.09463e+08 | 114724 | 0.0854685 | 2.93386 | 2(Tie) | true |
| simdjson (ondemand) | 970.566 | 0.209031 | 6276.74ms | 124597 | 2560 | 1.67658e+08 | 122428 | 0.239006 | 3.13095 | 4(Loss) | true |
