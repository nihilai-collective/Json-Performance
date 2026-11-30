
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1443.38 | 0.0712397 | 1047.28ms | 4857 | 4890 | 25558 | 3209.12 | 0.115403 | 3.58962 | 14.58 | 2.7239 | 0.00135688 | 8.25238e-05 | 2.34098e-05 | 1(Win) | true |
| simdjson (ondemand) | 1327.66 | 0.0430239 | 1070.79ms | 4857 | 4890 | 11017.6 | 3488.83 | 0.0967246 | 3.89956 | 15.5193 | 2.61211 | 0.00184344 | 2.81676e-05 | 3.74725e-06 | 2(Loss) | true |
