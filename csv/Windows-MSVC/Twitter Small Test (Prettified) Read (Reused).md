
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1706.98 | 0.236131 | 236.112ms | 3808 | 80 | 2018.99 | 2127.5 | 0.117371 | 1.44065 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1700.98 | 0.357734 | 240.735ms | 3808 | 40 | 2333.33 | 2135 | 0.0780031 | 1.43502 | 1(Tie) | true |
| Glaze | 1554.87 | 0.114799 | 263.942ms | 3808 | 320 | 2300.55 | 2335.62 | 0.268312 | 1.57264 | 3(Loss) | true |
| Jsonifier (two-stage) | 1010.88 | 0.231339 | 254.912ms | 3808 | 40 | 2762.82 | 3592.5 | 0.392791 | 2.42589 | 4(Loss) | true |
