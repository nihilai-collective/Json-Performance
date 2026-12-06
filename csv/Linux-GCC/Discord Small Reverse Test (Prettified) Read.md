
----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 937.454 | 0.0840791 | 1407.72ms | 6701 | 320 | 10512.5 | 6816.94 | 0.111454 | 5.52407 | 23.0034 | 4.54902 | 0.00552669 | 3.96396e-05 | 8.39427e-06 | 1(Win) | true |
| simdjson (ondemand) | 308.291 | 0.0732564 | 2811.75ms | 6701 | 40 | 9223.79 | 20729 | 0.0111772 | 16.7464 | 78.0998 | 16.3549 | 0.0365617 | 0.000108193 | 8.95389e-05 | 2(Loss) | true |
