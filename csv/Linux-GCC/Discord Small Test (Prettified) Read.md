
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2018.09 | 0.189978 | 1036.61ms | 6701 | 320 | 11581.2 | 3166.64 | 0.120054 | 2.58042 | 10.696 | 1.92733 | 0.000780201 | 2.0053e-05 | 4.19713e-06 | 1(Win) | true |
| simdjson (ondemand) | 1872.64 | 0.119447 | 1060.57ms | 6701 | 320 | 5317.09 | 3412.61 | 0.0287454 | 2.78107 | 10.9558 | 1.90986 | 0.000456555 | 5.50291e-05 | 2.61155e-05 | 2(Loss) | true |
