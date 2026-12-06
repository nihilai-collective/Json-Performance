
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2574.78 | 0.0733418 | 7541.06ms | 183677 | 320 | 796679 | 68032.3 | 0.0468334 | 1.98704 | 8.51732 | 1.60344 | 0.00229755 | 3.86208e-06 | 2.05864e-06 | 1(Win) | true |
| simdjson (ondemand) | 2372.53 | 0.0424718 | 8127.16ms | 183677 | 2560 | 2.51726e+06 | 73831.9 | 0.0634644 | 2.13282 | 9.49203 | 1.46688 | 0.00462402 | 1.33748e-05 | 5.43371e-06 | 2(Loss) | true |
