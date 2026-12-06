
----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 601.952 | 0.119661 | 1466.96ms | 4669 | 80 | 6267.85 | 7397.11 | 0.0511762 | 8.60642 | 37.3611 | 7.37374 | 0.0108803 | 3.74813e-05 | 1.07089e-05 | 1(Win) | true |
| simdjson (ondemand) | 239.844 | 0.0539345 | 2589.4ms | 4669 | 1280 | 128332 | 18565 | 0.00227658 | 21.3137 | 104.539 | 18.8897 | 0.0394544 | 5.38793e-05 | 7.69704e-06 | 2(Loss) | true |
