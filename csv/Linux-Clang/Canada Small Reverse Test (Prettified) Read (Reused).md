
----
### Canada Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2097.64 | 0.0404283 | 1342.94ms | 11579 | 2560 | 11595.5 | 5264.29 | 0.22535 | 2.47021 | 12.2973 | 2.24665 | 0.000850948 | 2.348e-05 | 7.48931e-06 | 1(Win) | true |
| simdjson (ondemand) | 1880.16 | 0.0323132 | 1410.38ms | 11579 | 4890 | 17612.6 | 5873.23 | 0.0988754 | 2.75272 | 13.5669 | 2.26626 | 0.0010684 | 1.79438e-05 | 3.05539e-06 | 2(Loss) | true |
