
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2651.79 | 0.0770733 | 1052.97ms | 8150 | 1280 | 6532.11 | 2931.01 | 0.101025 | 1.94116 | 8.5319 | 1.50982 | 0.0021737 | 1.82132e-05 | 8.6273e-07 | 1(Win) | true |
| simdjson (ondemand) | 2015.88 | 0.123524 | 1146.09ms | 8150 | 640 | 14516.7 | 3855.62 | 0.0923933 | 2.55565 | 10.1508 | 1.7492 | 0.00327128 | 2.62653e-05 | 1.03528e-05 | 2(Loss) | true |
