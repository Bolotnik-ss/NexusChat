TEMPLATE = subdirs

SUBDIRS += \
    Server \
    Client

# Упорядочиваем сборку, если нужно (сервер обычно независим)
Client.depends = Server

