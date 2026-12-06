
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2614.46 | 0.0550782 | 7603.92ms | 183677 | 640 | 871535 | 66999.7 | 0.0292788 | 1.94592 | 8.92394 | 1.5796 | 0.0020202 | 5.46986e-06 | 6.72036e-07 | 1(Win) | true |
| simdjson (ondemand) | 2505.58 | 0.0233359 | 7901.46ms | 183677 | 4890 | 1.30152e+06 | 69911 | 0.0242196 | 2.01656 | 9.77917 | 1.36456 | 0.00321326 | 7.76013e-06 | 4.10274e-06 | 2(Loss) | true |
