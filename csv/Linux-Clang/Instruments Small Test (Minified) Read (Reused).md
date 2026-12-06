
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1606.97 | 0.0486772 | 1002.92ms | 4669 | 2560 | 4657.17 | 2770.87 | 0.00919247 | 3.22431 | 13.6933 | 2.5528 | 0.00179065 | 4.38397e-05 | 6.52575e-06 | 1(Win) | true |
| simdjson (ondemand) | 1564.35 | 0.065588 | 1006.09ms | 4669 | 1280 | 4461.09 | 2846.37 | 0.0126548 | 3.31205 | 15.4686 | 2.23752 | 0.00185666 | 3.06209e-05 | 5.01981e-07 | 2(Loss) | true |
