
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2169.62 | 0.0429228 | 1084.43ms | 8150 | 2560 | 6052.92 | 3582.4 | 0.384344 | 2.38562 | 10.1014 | 1.85571 | 0.00231331 | 3.45571e-05 | 8.77109e-06 | 1(Win) | true |
| simdjson (ondemand) | 1722.72 | 0.0306103 | 1174.25ms | 8150 | 4890 | 9326.73 | 4511.72 | 0.198652 | 2.99633 | 11.7221 | 2.09509 | 0.00274485 | 4.80259e-05 | 1.90448e-05 | 2(Loss) | true |
