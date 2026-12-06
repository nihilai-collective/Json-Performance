
----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 631.482 | 0.0271843 | 1431.59ms | 4669 | 4890 | 17966.8 | 7051.2 | 0.151831 | 8.17901 | 36.4727 | 7.12552 | 0.00865724 | 6.47354e-05 | 2.22938e-05 | 1(Win) | true |
| simdjson (ondemand) | 242.12 | 0.0422628 | 2580.93ms | 4669 | 1280 | 77323.8 | 18390.5 | 0.0531667 | 21.1495 | 93.8518 | 19.1112 | 0.0554567 | 5.3712e-05 | 1.07089e-05 | 2(Loss) | true |
