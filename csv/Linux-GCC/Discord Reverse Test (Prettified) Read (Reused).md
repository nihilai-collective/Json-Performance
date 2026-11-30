
----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1023.49 | 0.0271076 | 8922.11ms | 83958 | 4890 | 2.19914e+06 | 78231.3 | 0.0505216 | 4.94006 | 22.6463 | 4.73325 | 0.00675924 | 1.98804e-05 | 1.17548e-05 | 1(Win) | true |
| simdjson (ondemand) | 301.419 | 0.0791167 | 7055.11ms | 83958 | 320 | 1.41341e+07 | 265638 | 0.0900859 | 16.7671 | 87.8985 | 18.5998 | 0.021434 | 6.04469e-05 | 4.1427e-05 | 2(Loss) | true |
