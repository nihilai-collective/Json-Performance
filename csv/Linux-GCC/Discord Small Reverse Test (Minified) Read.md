
----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 723.46 | 0.0720031 | 1362.5ms | 4857 | 2560 | 54406.5 | 6402.56 | 0.129969 | 7.10744 | 30.2289 | 5.91456 | 0.00733646 | 8.702e-05 | 3.07224e-05 | 1(Win) | true |
| simdjson (ondemand) | 221.609 | 0.0277438 | 2812.81ms | 4857 | 2560 | 86085.8 | 20901.6 | 0.143972 | 23.1472 | 107.526 | 22.6216 | 0.0492249 | 0.00012112 | 6.20078e-05 | 2(Loss) | true |
