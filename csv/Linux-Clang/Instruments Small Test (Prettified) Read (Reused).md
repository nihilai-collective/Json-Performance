
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2510.41 | 0.0450884 | 1024.87ms | 7932 | 2560 | 4725.47 | 3013.27 | 0.00571658 | 2.07272 | 8.76752 | 1.54841 | 0.0011996 | 2.06836e-05 | 1.96987e-06 | 1(Win) | true |
| simdjson (ondemand) | 2486.16 | 0.0382101 | 1035.81ms | 7932 | 4890 | 6609.58 | 3042.67 | 0.0403661 | 2.06707 | 9.60893 | 1.33787 | 0.00142577 | 2.70706e-05 | 3.40316e-06 | 2(Loss) | true |
