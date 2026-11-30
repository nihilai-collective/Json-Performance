
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2679.47 | 0.0463219 | 4081.69ms | 83958 | 2560 | 490501 | 29882.3 | 0.0846775 | 1.88943 | 8.74953 | 1.5978 | 0.00335845 | 2.34632e-05 | 1.39579e-05 | 1(Win) | true |
| simdjson (ondemand) | 2158.35 | 0.0434084 | 4784.88ms | 83958 | 2560 | 663849 | 37097.2 | 0.0371142 | 2.34441 | 9.61566 | 1.5883 | 0.00826962 | 2.80274e-05 | 1.70891e-05 | 2(Loss) | true |
