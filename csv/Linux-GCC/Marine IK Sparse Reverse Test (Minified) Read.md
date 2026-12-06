
----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3147.87 | 0.323715 | 7138.64ms | 1834197 | 320 | 1.03546e+09 | 555686 | 0.170309 | 1.62881 | 8.57542 | 1.61624 | 0.00625035 | 0.113234 | 2.33754e-06 | 1(Win) | true |
| simdjson (ondemand) | 2454.77 | 0.103995 | 9197.62ms | 1834197 | 80 | 4.39322e+07 | 712582 | 0.0278203 | 2.08143 | 12.8466 | 2.2796 | 0.00401325 | 0.15064 | 2.81458e-06 | 2(Loss) | true |
