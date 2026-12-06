
----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1020.01 | 0.0239048 | 8918.72ms | 83958 | 2560 | 901416 | 78497.7 | 0.159091 | 4.99363 | 22.8061 | 4.75315 | 0.00706057 | 8.97491e-06 | 4.12222e-06 | 1(Win) | true |
| simdjson (ondemand) | 307.305 | 0.175359 | 6892.09ms | 83958 | 80 | 1.67006e+07 | 260551 | 0.230846 | 16.507 | 87.907 | 18.6068 | 0.0190412 | 1.16129e-05 | 3.7221e-06 | 2(Loss) | true |
