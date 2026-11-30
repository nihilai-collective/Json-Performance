
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2968.06 | 0.0662829 | 5053.6ms | 94653 | 2560 | 1.04032e+06 | 30413.2 | 0.111787 | 1.68468 | 7.93281 | 1.56611 | 0.00542432 | 1.09281e-05 | 4.15993e-06 | 1(Win) | true |
| Glaze | 2168.01 | 0.0508201 | 6202.84ms | 94653 | 4890 | 2.18939e+06 | 41636.3 | 0.0168307 | 2.32267 | 11.9463 | 2.23867 | 0.00867086 | 3.33216e-05 | 2.39558e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2093.9 | 0.0387834 | 6313.82ms | 94653 | 4890 | 1.36697e+06 | 43110.2 | 0.0244128 | 2.39037 | 12.162 | 2.00103 | 0.0080588 | 1.08566e-05 | 4.2022e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1644.96 | 0.110809 | 7510.76ms | 94653 | 640 | 2.36641e+06 | 54875.7 | 0.00666234 | 3.03468 | 12.9964 | 2.24821 | 0.00744066 | 1.14398e-05 | 4.85325e-06 | 4(Loss) | true |
