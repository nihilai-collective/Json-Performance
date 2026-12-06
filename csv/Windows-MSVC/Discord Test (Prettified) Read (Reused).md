
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1829.63 | 0.119787 | 5012.36ms | 83958 | 2560 | 7.03492e+06 | 43762.1 | 0.376936 | 1.35224 | 1(Win) | true |
| Jsonifier (two-stage) | 1795.1 | 0.238858 | 5140.78ms | 83958 | 640 | 7.26448e+06 | 44603.9 | 0.266591 | 1.37822 | 2(Loss) | true |
| Glaze | 1572.17 | 0.231813 | 5643.23ms | 83958 | 640 | 8.92033e+06 | 50928.8 | 0.155483 | 1.5739 | 3(Loss) | true |
| simdjson (ondemand) | 1293.35 | 0.398414 | 6928.84ms | 83958 | 160 | 9.73383e+06 | 61908.1 | 0.262803 | 1.91345 | 4(Loss) | true |
