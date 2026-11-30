
----
### Random Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 936.139 | 0.105845 | 1261.83ms | 4926 | 640 | 18056.2 | 5018.27 | 0.0549252 | 5.4496 | 24.1701 | 4.86683 | 0.00895345 | 4.53588e-05 | 1.3005e-05 | 1(Win) | true |
| simdjson (ondemand) | 524.854 | 0.0434928 | 1661.88ms | 4926 | 2560 | 38796 | 8950.68 | 0.546609 | 9.7428 | 46.6115 | 8.37373 | 0.0151205 | 0.000123468 | 8.35807e-05 | 2(Loss) | true |
