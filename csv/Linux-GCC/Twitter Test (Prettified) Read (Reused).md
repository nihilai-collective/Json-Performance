
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2881.33 | 0.0686479 | 6789.73ms | 360584 | 640 | 4.29598e+06 | 119348 | 0.112273 | 1.75431 | 6.71503 | 1.10641 | 0.00671408 | 1.65877e-05 | 9.17782e-06 | 1(Win) | true |
| simdjson (ondemand) | 2566.49 | 0.079701 | 8013.28ms | 360584 | 640 | 7.29861e+06 | 133988 | 0.0470972 | 1.96553 | 7.19379 | 1.12739 | 0.00825888 | 2.13932e-05 | 2.72561e-06 | 2(Loss) | true |
