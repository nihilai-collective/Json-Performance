
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2221.92 | 0.0574465 | 1304.38ms | 11579 | 1280 | 10433.4 | 4969.85 | 0.0239155 | 2.3127 | 10.4029 | 1.90578 | 0.00102759 | 1.92293e-05 | 4.79046e-06 | 1(Win) | true |
| simdjson (ondemand) | 2119.99 | 0.0365517 | 1332.45ms | 11579 | 4890 | 17725.5 | 5208.8 | 0.0394317 | 2.43582 | 11.7952 | 1.95069 | 0.00080445 | 4.49477e-05 | 2.08225e-05 | 2(Loss) | true |
