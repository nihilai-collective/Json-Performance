
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10236.7 | 0.0819783 | 828.322ms | 11812 | 2560 | 2083.35 | 1100.43 | 0.243644 | 0.513976 | 2.56849 | 0.1915 | 8.63462e-05 | 1.02518e-05 | 2.91018e-06 | 1(Win) | true |
| simdjson (stage-1) | 9484.15 | 0.0311391 | 835.639ms | 11812 | 160 | 21.8868 | 1187.75 | 0.0126273 | 0.561901 | 2.59042 | 0.11683 | 0.000169319 | 8.99509e-06 | 0 | 2(Loss) | true |
