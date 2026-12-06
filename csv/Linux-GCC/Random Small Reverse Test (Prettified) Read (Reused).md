
----
### Random Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1432.27 | 0.0681175 | 1318.3ms | 8051 | 320 | 4266.97 | 5360.76 | 0.136629 | 3.62369 | 15.803 | 2.96609 | 0.00388772 | 2.63942e-05 | 3.1052e-06 | 1(Win) | true |
| simdjson (ondemand) | 845.723 | 0.0761904 | 1697.03ms | 8051 | 1280 | 61242.5 | 9078.66 | 0.346798 | 6.0193 | 24.9949 | 4.77618 | 0.0145323 | 2.5812e-05 | 5.72522e-06 | 2(Loss) | true |
