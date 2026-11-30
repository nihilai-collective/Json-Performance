
----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4529.94 | 0.0756105 | 880.533ms | 7932 | 4890 | 7795.68 | 1669.9 | 0.00600099 | 1.16218 | 4.9884 | 0.823122 | 0.00102345 | 1.36642e-05 | 2.16565e-06 | 1(Win) | true |
| simdjson (ondemand) | 3915.99 | 0.0367959 | 912.382ms | 7932 | 4890 | 2470.53 | 1931.71 | 0.00184389 | 1.31947 | 6.23008 | 0.913641 | 0.00156233 | 1.25814e-05 | 1.54689e-06 | 2(Loss) | true |
