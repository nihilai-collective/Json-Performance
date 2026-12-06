
----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1793.61 | 0.135823 | 8880.12ms | 5373214 | 80 | 1.20463e+09 | 2.85698e+06 | 0.225642 | 2.81531 | 14.3742 | 2.69491 | 0.00546322 | 0.0998989 | 0.00134534 | 1(Win) | true |
| simdjson (ondemand) | 1617.25 | 0.118853 | 9851.47ms | 5373214 | 80 | 1.13456e+09 | 3.16853e+06 | 0.0235974 | 3.12711 | 15.4812 | 2.67944 | 0.0053547 | 0.119559 | 0.00125855 | 2(Loss) | true |
