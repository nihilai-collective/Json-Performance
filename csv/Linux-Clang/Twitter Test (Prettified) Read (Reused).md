
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2848.67 | 0.0394017 | 7270.34ms | 360584 | 1280 | 2.8958e+06 | 120716 | 0.416838 | 1.77788 | 7.00479 | 1.15018 | 0.00385342 | 1.31991e-05 | 9.84081e-06 | 1(Win) | true |
| simdjson (ondemand) | 2454.59 | 0.139884 | 8310.41ms | 360584 | 1280 | 4.9159e+07 | 140097 | 0.0578897 | 2.05198 | 7.54058 | 1.12182 | 0.00804528 | 6.38959e-05 | 1.04475e-05 | 2(Loss) | true |
