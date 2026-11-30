
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1529.11 | 0.506105 | 77.6648ms | 1213 | 80 | 1172.78 | 756.525 | 0.0858454 | 1.56062 | 1(Win) | true |
| Glaze | 868.633 | 0.358756 | 134.232ms | 1213 | 4890 | 111624 | 1331.76 | 0.0955351 | 2.79116 | 2(Loss) | true |
| simdjson (ondemand) | 292.002 | 0.102367 | 398.011ms | 1213 | 80 | 1315.7 | 3961.64 | 0.0919025 | 8.41884 | 3(Loss) | true |
