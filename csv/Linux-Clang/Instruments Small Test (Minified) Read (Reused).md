
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1565.39 | 0.0464189 | 1010.93ms | 4669 | 4890 | 8525.18 | 2844.48 | 0.14458 | 3.29654 | 13.7616 | 2.59756 | 0.00184899 | 3.53022e-05 | 5.65011e-06 | 1(Win) | true |
| simdjson (ondemand) | 1549.96 | 0.0594619 | 1011.89ms | 4669 | 2560 | 7470.05 | 2872.78 | 0.000299145 | 3.3443 | 15.4571 | 2.2356 | 0.00150176 | 2.76926e-05 | 5.01981e-06 | 2(Loss) | true |
