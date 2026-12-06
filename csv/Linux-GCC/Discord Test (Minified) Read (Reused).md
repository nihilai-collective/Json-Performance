
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2010.53 | 0.0827599 | 3736.61ms | 56369 | 160 | 78346.6 | 26738.1 | 0.0574651 | 2.52186 | 11.5938 | 2.20204 | 0.00411729 | 8.09399e-06 | 1.66315e-06 | 1(Win) | true |
| simdjson (ondemand) | 1540.77 | 0.0231062 | 4585.81ms | 56369 | 4890 | 317810 | 34890 | 0.167245 | 3.30669 | 13.6447 | 2.35144 | 0.00923739 | 1.27302e-05 | 3.35214e-06 | 2(Loss) | true |
