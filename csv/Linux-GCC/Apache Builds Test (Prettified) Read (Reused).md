
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2911.66 | 0.045892 | 6078.03ms | 124597 | 2560 | 897941 | 40810 | 0.0559737 | 1.73682 | 8.4095 | 1.4885 | 0.00420506 | 1.26313e-05 | 8.42403e-06 | 1(Win) | true |
| simdjson (ondemand) | 2168.51 | 0.0677293 | 7470.59ms | 124597 | 4890 | 6.73524e+06 | 54795.6 | 0.0244775 | 2.33122 | 9.5285 | 1.71995 | 0.00615888 | 2.88669e-05 | 2.12825e-05 | 2(Loss) | true |
