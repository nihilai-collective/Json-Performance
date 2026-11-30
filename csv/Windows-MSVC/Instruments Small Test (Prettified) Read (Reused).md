
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2713.24 | 0.100388 | 296.522ms | 7932 | 4890 | 38305.9 | 2788.02 | 0.0199257 | 1.11247 | 1(Win) | true |
| Jsonifier (two-stage) | 2511.65 | 0.201915 | 318.678ms | 7932 | 4890 | 180839 | 3011.78 | 0.366291 | 1.20262 | 2(Loss) | true |
| Glaze | 1988.71 | 0.219184 | 397.811ms | 7932 | 320 | 22242.9 | 3803.75 | 0.0822233 | 1.52187 | 3(Loss) | true |
| simdjson (ondemand) | 1589.53 | 0.130791 | 499.115ms | 7932 | 4890 | 189448 | 4758.98 | 0.0425562 | 1.90348 | 4(Loss) | true |
