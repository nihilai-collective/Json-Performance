
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2961.12 | 0.046776 | 881.128ms | 4390 | 640 | 279.926 | 1413.87 | 0.148969 | 1.78936 | 8.78064 | 1.43667 | 0.00059617 | 2.3135e-05 | 3.55923e-06 | 1(Win) | true |
| Glaze | 2179.81 | 0.0756541 | 926.22ms | 4390 | 1280 | 2702.5 | 1920.64 | 0.0623554 | 2.41064 | 11.6367 | 2.27198 | 0.000627847 | 2.13554e-05 | 1.95757e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1819.52 | 0.181407 | 974.062ms | 4390 | 40 | 696.921 | 2300.95 | 0.312658 | 2.88432 | 13.436 | 2.08588 | 0.00366173 | 7.40319e-05 | 6.26424e-05 | 3(Loss) | true |
| simdjson (reflection) | 1685.23 | 0.0567373 | 983.185ms | 4390 | 2560 | 5086.13 | 2484.31 | 0.0268476 | 3.08422 | 12.2212 | 1.88337 | 0.00148064 | 4.18209e-05 | 1.42369e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1293.79 | 0.0397953 | 1065.81ms | 4390 | 4890 | 8109.1 | 3235.93 | 0.117161 | 4.01099 | 15.9565 | 2.76538 | 0.00347252 | 4.45798e-05 | 1.5745e-05 | 5(Loss) | true |
