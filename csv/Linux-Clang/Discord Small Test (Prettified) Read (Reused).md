
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2400.75 | 0.0357616 | 1011.1ms | 6701 | 4890 | 4431.29 | 2661.91 | 0.290364 | 2.16554 | 8.99284 | 1.53559 | 0.0011756 | 2.53602e-05 | 2.71607e-06 | 1(Win) | true |
| simdjson (ondemand) | 2152.9 | 0.116597 | 1037.92ms | 6701 | 80 | 958.281 | 2968.35 | 0.0809184 | 2.42723 | 9.98135 | 1.55574 | 0.000740561 | 6.90195e-05 | 2.05193e-05 | 2(Loss) | true |
