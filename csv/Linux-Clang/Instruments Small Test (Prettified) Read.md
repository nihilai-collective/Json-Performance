
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2345.58 | 0.0433632 | 1039.36ms | 7932 | 4890 | 9563.47 | 3225.02 | 0.150509 | 2.2156 | 10.063 | 1.4381 | 0.00135593 | 2.35643e-05 | 4.40864e-06 | 1(Win) | true |
| Jsonifier (generic) | 2292.75 | 0.0532202 | 1046.34ms | 7932 | 2560 | 7893.06 | 3299.33 | 0.116138 | 2.25942 | 9.25845 | 1.66162 | 0.0015135 | 2.13238e-05 | 3.0533e-06 | 2(Loss) | true |
