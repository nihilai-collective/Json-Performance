
----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1162.46 | 0.0211974 | 8506.62ms | 94653 | 2560 | 693611 | 77652.6 | 0.0752684 | 4.35412 | 20.8088 | 4.17237 | 0.00961061 | 1.60743e-05 | 1.06887e-05 | 1(Win) | true |
| simdjson (ondemand) | 701.064 | 0.0543762 | 6936.52ms | 94653 | 640 | 3.13726e+06 | 128759 | 0.0338127 | 7.25918 | 34.1856 | 7.08527 | 0.0122988 | 1.75476e-05 | 1.05979e-05 | 2(Loss) | true |
