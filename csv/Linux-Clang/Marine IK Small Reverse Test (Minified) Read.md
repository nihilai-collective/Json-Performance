
----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 373.811 | 0.0253919 | 1900.62ms | 4604 | 4890 | 43497.5 | 11745.8 | 0.197207 | 13.6871 | 60.3936 | 13.2374 | 0.013445 | 0.000140449 | 6.30287e-05 | 1(Win) | true |
| simdjson (ondemand) | 236.719 | 0.0761809 | 2584.39ms | 4604 | 640 | 127784 | 18548.2 | 0.0148369 | 21.5537 | 107.146 | 21.522 | 0.0200352 | 0.000283381 | 0.0001422 | 2(Loss) | true |
