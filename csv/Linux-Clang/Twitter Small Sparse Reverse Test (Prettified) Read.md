
----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5051.62 | 0.0363148 | 794.66ms | 3770 | 1280 | 85.5063 | 711.723 | 0.300192 | 1.05876 | 4.44403 | 0.679841 | 0.000796999 | 1.86505e-05 | 3.31565e-06 | 1(Win) | true |
| simdjson (ondemand) | 4528.47 | 0.170309 | 802.178ms | 3770 | 160 | 292.531 | 793.944 | 0.0969206 | 1.17455 | 5.02918 | 0.694695 | 0.000966512 | 2.15517e-05 | 1.82361e-05 | 2(Loss) | true |
