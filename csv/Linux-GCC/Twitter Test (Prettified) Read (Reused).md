
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 3497.18 | 0.101182 | 5021.41ms | 631514 | 640 | 1.94321e+07 | 172213 | 0.106702 | 1.44174 | 5.30343 | 0.760882 | 0.00615754 | 0.00211867 | 4.52781e-06 | 1(Tie) | true |
| Jsonifier (generic) STATISTICAL TIE | 3489.92 | 0.0597288 | 9974ms | 631514 | 2560 | 2.71984e+07 | 172571 | 0.174636 | 1.44259 | 5.2712 | 0.820722 | 0.00683704 | 0.000361364 | 1.27199e-05 | 1(Tie) | true |
