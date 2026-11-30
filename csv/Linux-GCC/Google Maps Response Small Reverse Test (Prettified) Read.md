
----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1621.1 | 0.0434992 | 1271.66ms | 9378 | 2560 | 14743.5 | 5516.95 | 0.0609644 | 3.19191 | 14.2372 | 2.7637 | 0.00518809 | 4.78597e-05 | 1.90772e-05 | 1(Win) | true |
| simdjson (ondemand) | 1515.72 | 0.144507 | 1341.1ms | 9378 | 80 | 5816.3 | 5900.52 | 0.072928 | 3.41825 | 15.2049 | 2.84976 | 0.00340158 | 1.06633e-05 | 0 | 2(Loss) | true |
