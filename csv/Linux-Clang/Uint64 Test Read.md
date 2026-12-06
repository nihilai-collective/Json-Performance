
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2570.77 | 0.0696921 | 748.046ms | 1213 | 1280 | 125.885 | 449.985 | 0.260582 | 2.21761 | 10.5095 | 2.70074 | 0.0008463 | 0.000109491 | 4.05761e-05 | 1(Win) | true |
| simdjson (stage-1) | 925.372 | 0.0719942 | 834.529ms | 1213 | 160 | 129.6 | 1250.1 | 0.0339857 | 5.64684 | 24.676 | 5.50206 | 0.00205585 | 0.00010305 | 2.57626e-05 | 2(Loss) | true |
