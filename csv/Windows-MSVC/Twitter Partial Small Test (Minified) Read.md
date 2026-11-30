
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5402.28 | 0.661816 | 56.0776ms | 2889 | 80 | 911.392 | 510 | 0.492611 | 0.434441 | 1(Win) | true |
| Jsonifier | 5276.2 | 0.44551 | 57.5996ms | 2889 | 320 | 1731.88 | 522.188 | 0.179211 | 0.442713 | 2(Loss) | true |
| simdjson (ondemand) | 2986.63 | 0.509287 | 97.2293ms | 2889 | 80 | 1765.82 | 922.5 | 0 | 0.802657 | 3(Loss) | true |
| Glaze | 2707.78 | 0.296151 | 107.177ms | 2889 | 160 | 1452.83 | 1017.5 | 0.367197 | 0.889495 | 4(Loss) | true |
