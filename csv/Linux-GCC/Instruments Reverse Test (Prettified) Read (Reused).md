
----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1037.29 | 0.0181697 | 9128.55ms | 183677 | 2560 | 2.41018e+06 | 168871 | 0.145068 | 4.87491 | 22.659 | 4.44882 | 0.00497898 | 3.31594e-05 | 2.66454e-05 | 1(Win) | true |
| simdjson (ondemand) | 430.676 | 0.133339 | 5305.61ms | 183677 | 80 | 2.35295e+07 | 406728 | 0.0275292 | 11.7885 | 52.8806 | 10.6232 | 0.048671 | 5.57364e-05 | 3.43674e-05 | 2(Loss) | true |
