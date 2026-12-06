"""CrossNFe para Python: acesso à CppNFe (NF-e) pela biblioteca nativa da CrossNFe.

Exemplo::

    from crossnfe import Session

    with Session() as session:
        root = session.root
        nota = root.notafiscal.NFe.add()
        nota.infNFe.det.add().prod.cProd = "001"
        root.notafiscal.execute("gerar")
        print(nota.XMLOriginal)

Os nomes de objetos e campos seguem a CppNFe, inclusive a capitalização.
Os enums ficam em ``crossnfe.enums`` (``IntEnum`` com os códigos internos do C++).
"""
from ._native import CrossNFeError, Items, Model, Node, Session, library_path
from . import enums, models

__version__ = "0.2.0"
__all__ = ["CrossNFeError", "Items", "Model", "Node", "Session", "enums", "library_path", "models", "__version__"]
