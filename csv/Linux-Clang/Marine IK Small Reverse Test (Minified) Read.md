
----
### Marine IK Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 380.505 | 0.0637031 | 1881.3ms | 4604 | 640 | 34582.2 | 11539.2 | 0.00521294 | 13.5174 | 62.0224 | 13.4227 | 0.0160974 | 4.07255e-05 | 9.16323e-06 | 1(Win) | true |
| simdjson (ondemand) | 231.253 | 0.0612168 | 2646.33ms | 4604 | 320 | 43230.4 | 18986.7 | 0.0550083 | 22.2825 | 110.893 | 22.2676 | 0.0242622 | 7.87359e-05 | 2.98653e-05 | 2(Loss) | true |
