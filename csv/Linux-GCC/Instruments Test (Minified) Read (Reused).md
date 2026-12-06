
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3121.18 | 0.0798296 | 3557.29ms | 108313 | 2560 | 1.78686e+06 | 33094.9 | 0.0519082 | 0.792606 | 1(Win) | true |
| Jsonifier (two-stage) | 2508.8 | 0.097008 | 4213.63ms | 108313 | 1280 | 2.042e+06 | 41173.3 | 0.0329281 | 0.986192 | 2(Loss) | true |
| Glaze | 1863.41 | 0.0531445 | 5718.58ms | 108313 | 2560 | 2.22179e+06 | 55433.5 | 0.0676254 | 1.32803 | 3(Loss) | true |
| simdjson (reflection) | 1764.92 | 0.0514842 | 6104.93ms | 108313 | 2560 | 2.32433e+06 | 58526.9 | 0.261122 | 1.40217 | 4(Loss) | true |
| simdjson (ondemand) | 1339.24 | 0.245626 | 8097.82ms | 108313 | 80 | 2.87135e+06 | 77129.9 | 0.0945237 | 1.84805 | 5(Loss) | true |
