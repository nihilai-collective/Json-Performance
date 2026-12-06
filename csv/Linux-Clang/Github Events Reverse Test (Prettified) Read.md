
----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1086.49 | 0.0298309 | 6466.97ms | 65103 | 2560 | 743915 | 57144.6 | 0.0438326 | 4.67902 | 16.5899 | 3.35749 | 0.0139495 | 5.3821e-05 | 3.37626e-05 | 1(Win) | true |
| simdjson (ondemand) | 554.6 | 0.072976 | 6112.41ms | 65103 | 1280 | 8.54305e+06 | 111949 | 0.0269084 | 9.16499 | 33.2507 | 5.95984 | 0.0491865 | 8.49615e-05 | 3.57846e-05 | 2(Loss) | true |
