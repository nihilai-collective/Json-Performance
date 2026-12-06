
----
### Random Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1247.53 | 0.0379301 | 1340.1ms | 8051 | 2560 | 13951 | 6154.59 | 0.072318 | 4.15295 | 17.9091 | 3.42442 | 0.00414787 | 8.12205e-05 | 4.81307e-05 | 1(Win) | true |
| simdjson (ondemand) | 767.779 | 0.0481141 | 1727.35ms | 8051 | 4890 | 113209 | 10000.3 | 0.167659 | 6.60325 | 26.956 | 5.20706 | 0.0147695 | 7.82334e-05 | 3.44176e-05 | 2(Loss) | true |
