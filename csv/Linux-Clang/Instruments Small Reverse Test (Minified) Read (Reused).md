
----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 626.258 | 0.0287218 | 1439.88ms | 4669 | 4890 | 20392.6 | 7110.01 | 0.315605 | 8.17905 | 36.5472 | 7.18934 | 0.0100008 | 5.50557e-05 | 1.08184e-05 | 1(Win) | true |
| simdjson (ondemand) | 241.996 | 0.0245082 | 2566.7ms | 4669 | 4890 | 99440.9 | 18399.9 | 0.22106 | 20.9993 | 103.742 | 18.7094 | 0.038468 | 5.05006e-05 | 8.05907e-06 | 2(Loss) | true |
