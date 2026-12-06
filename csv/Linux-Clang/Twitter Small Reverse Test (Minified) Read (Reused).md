
----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 848.002 | 0.0531865 | 1050.88ms | 2889 | 1280 | 3822.22 | 3249.01 | 0.0513401 | 6.1473 | 26.3323 | 4.97543 | 0.00260579 | 8.92394e-05 | 3.48845e-05 | 1(Win) | true |
| simdjson (ondemand) | 376.618 | 0.0581775 | 1457ms | 2889 | 1280 | 23185.3 | 7315.55 | 0.0478662 | 13.7246 | 63.6317 | 10.8885 | 0.0134857 | 5.89521e-05 | 2.97465e-06 | 2(Loss) | true |
