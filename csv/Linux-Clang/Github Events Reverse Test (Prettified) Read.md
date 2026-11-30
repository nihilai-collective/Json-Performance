
----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1086.89 | 0.0314165 | 6458.99ms | 65103 | 2560 | 824492 | 57123.6 | 0.0467722 | 4.69518 | 16.5125 | 3.33183 | 0.0138794 | 9.79098e-05 | 6.86772e-05 | 1(Win) | true |
| simdjson (ondemand) | 544.87 | 0.140341 | 6210.25ms | 65103 | 320 | 8.18343e+06 | 113948 | 0.0285682 | 9.37139 | 33.2522 | 5.96533 | 0.0557017 | 0.000107618 | 7.73774e-05 | 2(Loss) | true |
