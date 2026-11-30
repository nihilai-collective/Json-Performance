
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1385.7 | 0.169934 | 1605.49ms | 11812 | 30 | 5725.18 | 8129.3 | 0.153529 | 3.73763 | 17.0544 | 3.14502 | 0.00498081 | 3.66859e-05 | 2.82199e-06 | 1(Win) | true |
| simdjson (ondemand) | 1125.96 | 0.0687498 | 1788.38ms | 11812 | 4890 | 231342 | 10004.6 | 0.0994939 | 4.49917 | 19.1995 | 3.28251 | 0.00663444 | 6.21357e-05 | 2.867e-05 | 2(Loss) | true |
