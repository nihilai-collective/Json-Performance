
----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1512.6 | 0.0264713 | 7973.49ms | 94653 | 4890 | 1.22034e+06 | 59677.6 | 0.0329519 | 3.34384 | 16.5707 | 3.26598 | 0.00742449 | 1.57588e-05 | 9.66613e-06 | 1(Win) | true |
| simdjson (ondemand) | 802.641 | 0.151009 | 6770.65ms | 94653 | 40 | 1.15369e+06 | 112464 | 0.0183285 | 6.29761 | 30.3873 | 6.20608 | 0.0096101 | 6.60307e-06 | 2.3771e-06 | 2(Loss) | true |
