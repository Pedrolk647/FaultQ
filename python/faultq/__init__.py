"""FaultQ: Interactive High-Performance QEC & Circuit Benchmarking Suite."""

from importlib.metadata import PackageNotFoundError, version

try:
    __version__ = version("faultq")
except PackageNotFoundError:
    __version__ = "0.1.0.dev0"

try:
    from faultq._core import Circuit, OpType, Prng
except ImportError as exc:  # pragma: no cover - surfaced clearly if extension not built yet
    raise ImportError(
        "FaultQ C++20 extension module '_core' is not built. "
        "Run `uv pip install -e '.[dev]'` from the repository root."
    ) from exc

__all__ = ["Circuit", "OpType", "Prng", "__version__"]
