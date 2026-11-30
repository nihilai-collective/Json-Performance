
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2517.09 | 0.0149433 | 7695.7ms | 183677 | 4890 | 528823 | 69591.4 | 0.0191589 | 2.00928 | 8.46429 | 1.61048 | 0.00215153 | 1.25164e-05 | 8.35801e-06 | 1(Win) | true |
| simdjson (ondemand) | 2376.05 | 0.0291703 | 8101.3ms | 183677 | 4890 | 2.26148e+06 | 73722.5 | 0.0770687 | 2.12517 | 9.50932 | 1.46843 | 0.0053231 | 2.27159e-05 | 1.48044e-05 | 2(Loss) | true |
