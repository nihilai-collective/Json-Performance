
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14147.1 | 0.0493792 | 1963.51ms | 183677 | 1280 | 47849.1 | 12381.9 | 0.119859 | 0.362882 | 2.0355 | 0.128737 | 4.10835e-05 | 1.67158e-06 | 8.50678e-07 | 1(Win) | true |
| simdjson (stage-1) | 12767.8 | 0.022941 | 2089.38ms | 183677 | 4890 | 48440.8 | 13719.5 | 0.068784 | 0.400136 | 1.9277 | 0.0823512 | 2.80044e-05 | 1.25253e-06 | 4.46458e-07 | 2(Loss) | true |
